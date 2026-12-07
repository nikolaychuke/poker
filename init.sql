CREATE TABLE IF NOT EXISTS players (
    id SERIAL PRIMARY KEY,
    name VARCHAR(100) UNIQUE NOT NULL
);

CREATE TABLE IF NOT EXISTS games (
    id SERIAL PRIMARY KEY,
    player_id INTEGER REFERENCES players(id) ON DELETE CASCADE,
    mode INTEGER NOT NULL,
    initial_stack INTEGER NOT NULL,
    opponents_count INTEGER NOT NULL,
    final_stack INTEGER NOT NULL,
    result VARCHAR(20) NOT NULL,
    played_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP
);

CREATE TABLE IF NOT EXISTS hands (
    id SERIAL PRIMARY KEY,
    game_id INTEGER REFERENCES games(id) ON DELETE CASCADE,
    hand_number INTEGER NOT NULL,
    player_cards VARCHAR(50) NOT NULL,
    board_cards VARCHAR(100) NOT NULL,
    opponents_cards TEXT NOT NULL,
    action VARCHAR(50) NOT NULL,
    result VARCHAR(20) NOT NULL,
    winning_reason TEXT NOT NULL,
    stack_after INTEGER NOT NULL
);