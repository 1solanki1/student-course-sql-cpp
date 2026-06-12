#ifndef DATABASE_H
#define DATABASE_H

#include "sqlite3.h"

#include <stdexcept>
#include <string>

class SqliteError : public std::runtime_error {
public:
    explicit SqliteError(const std::string& message);
};

class Statement {
public:
    Statement(sqlite3* connection, const std::string& sql);
    ~Statement();

    Statement(const Statement&) = delete;
    Statement& operator=(const Statement&) = delete;

    Statement(Statement&& other);
    Statement& operator=(Statement&& other);

    void bindInt(int index, int value);
    void bindInt64(int index, long long value);
    void bindDouble(int index, double value);
    void bindText(int index, const std::string& value);
    void bindNull(int index);

    bool step();
    void execute();
    void reset();

    int columnInt(int index) const;
    long long columnInt64(int index) const;
    double columnDouble(int index) const;
    std::string columnText(int index) const;
    bool columnIsNull(int index) const;

private:
    sqlite3_stmt* statement_;

    void throwOnBindError(int result);
};

class Database {
public:
    explicit Database(const std::string& filePath);
    ~Database();

    Database(const Database&) = delete;
    Database& operator=(const Database&) = delete;

    void execute(const std::string& sql);
    Statement prepare(const std::string& sql);

    long long lastInsertId() const;
    int changes() const;

private:
    sqlite3* connection_;
};

#endif
