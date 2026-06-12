#include "Database.h"

#include <sstream>

SqliteError::SqliteError(const std::string& message)
    : std::runtime_error(message) {
}

Statement::Statement(sqlite3* connection, const std::string& sql)
    : statement_(NULL) {
    int result = sqlite3_prepare_v2(connection, sql.c_str(), -1, &statement_, NULL);
    if (result != SQLITE_OK) {
        std::ostringstream message;
        message << "SQL prepare failed: " << sqlite3_errmsg(connection) << "\nQuery: " << sql;
        throw SqliteError(message.str());
    }
}

Statement::~Statement() {
    if (statement_ != NULL) {
        sqlite3_finalize(statement_);
    }
}

Statement::Statement(Statement&& other)
    : statement_(other.statement_) {
    other.statement_ = NULL;
}

Statement& Statement::operator=(Statement&& other) {
    if (this != &other) {
        if (statement_ != NULL) {
            sqlite3_finalize(statement_);
        }
        statement_ = other.statement_;
        other.statement_ = NULL;
    }
    return *this;
}

void Statement::bindInt(int index, int value) {
    throwOnBindError(sqlite3_bind_int(statement_, index, value));
}

void Statement::bindInt64(int index, long long value) {
    throwOnBindError(sqlite3_bind_int64(statement_, index, value));
}

void Statement::bindDouble(int index, double value) {
    throwOnBindError(sqlite3_bind_double(statement_, index, value));
}

void Statement::bindText(int index, const std::string& value) {
    throwOnBindError(sqlite3_bind_text(statement_, index, value.c_str(), -1, SQLITE_TRANSIENT));
}

void Statement::bindNull(int index) {
    throwOnBindError(sqlite3_bind_null(statement_, index));
}

bool Statement::step() {
    int result = sqlite3_step(statement_);
    if (result == SQLITE_ROW) {
        return true;
    }
    if (result == SQLITE_DONE) {
        return false;
    }
    throw SqliteError(sqlite3_errmsg(sqlite3_db_handle(statement_)));
}

void Statement::execute() {
    int result = sqlite3_step(statement_);
    if (result != SQLITE_DONE) {
        throw SqliteError(sqlite3_errmsg(sqlite3_db_handle(statement_)));
    }
}

void Statement::reset() {
    sqlite3_reset(statement_);
    sqlite3_clear_bindings(statement_);
}

int Statement::columnInt(int index) const {
    return sqlite3_column_int(statement_, index);
}

long long Statement::columnInt64(int index) const {
    return sqlite3_column_int64(statement_, index);
}

double Statement::columnDouble(int index) const {
    return sqlite3_column_double(statement_, index);
}

std::string Statement::columnText(int index) const {
    const unsigned char* text = sqlite3_column_text(statement_, index);
    if (text == NULL) {
        return "";
    }
    return reinterpret_cast<const char*>(text);
}

bool Statement::columnIsNull(int index) const {
    return sqlite3_column_type(statement_, index) == SQLITE_NULL;
}

void Statement::throwOnBindError(int result) {
    if (result != SQLITE_OK) {
        throw SqliteError(sqlite3_errmsg(sqlite3_db_handle(statement_)));
    }
}

Database::Database(const std::string& filePath)
    : connection_(NULL) {
    int result = sqlite3_open(filePath.c_str(), &connection_);
    if (result != SQLITE_OK) {
        std::string message = "Could not open database: ";
        message += sqlite3_errmsg(connection_);
        sqlite3_close(connection_);
        connection_ = NULL;
        throw SqliteError(message);
    }

    execute("PRAGMA foreign_keys = ON;");
}

Database::~Database() {
    if (connection_ != NULL) {
        sqlite3_close(connection_);
    }
}

void Database::execute(const std::string& sql) {
    char* errorMessage = NULL;
    int result = sqlite3_exec(connection_, sql.c_str(), NULL, NULL, &errorMessage);
    if (result != SQLITE_OK) {
        std::string message = errorMessage == NULL ? "SQL execution failed" : errorMessage;
        sqlite3_free(errorMessage);
        throw SqliteError(message);
    }
}

Statement Database::prepare(const std::string& sql) {
    return Statement(connection_, sql);
}

long long Database::lastInsertId() const {
    return sqlite3_last_insert_rowid(connection_);
}

int Database::changes() const {
    return sqlite3_changes(connection_);
}
