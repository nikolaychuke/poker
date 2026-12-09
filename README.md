# Poker Simulator

Упрощённый консольный симулятор покера с сохранением истории

## Запуск
export DB_HOST=localhost
export DB_PORT=5432
export DB_NAME=poker_db
export DB_USER=postgres
export DB_PASSWORD=postgres
mkdir build && cd build
make
./poker_simulator
