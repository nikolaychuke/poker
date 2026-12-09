#pragma once
#include <string>
#include <stdexcept>
#include <cstdlib>

using namespace std;

class Database {
public:
    static string getConnectionString() {
        const char* host = getenv("DB_HOST");
        const char* port = getenv("DB_PORT");
        const char* dbname = getenv("DB_NAME");
        const char* user = getenv("DB_USER");
        const char* pass = getenv("DB_PASSWORD");

        if (!host || !dbname || !user) {
            throw runtime_error("Ошибка: не заданы переменные окружения БД (DB_HOST, DB_NAME, DB_USER).");
        }
        return "host=" + string(host) + " port=" + (port ? port : "5432") +
               " dbname=" + dbname + " user=" + user + " password=" + (pass ? pass : "");
    }
};