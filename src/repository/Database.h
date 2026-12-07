#pragma once
#include <string>
#include <stdexcept>
#include <cstdlib>

class Database {
public:
    static std::string getConnectionString() {
        const char* host = std::getenv("DB_HOST");
        const char* port = std::getenv("DB_PORT");
        const char* dbname = std::getenv("DB_NAME");
        const char* user = std::getenv("DB_USER");
        const char* pass = std::getenv("DB_PASSWORD");

        if (!host || !dbname || !user) {
            throw std::runtime_error("Ошибка: не заданы переменные окружения БД (DB_HOST, DB_NAME, DB_USER).");
        }
        return "host=" + std::string(host) + " port=" + (port ? port : "5432") +
               " dbname=" + dbname + " user=" + user + " password=" + (pass ? pass : "");
    }
};