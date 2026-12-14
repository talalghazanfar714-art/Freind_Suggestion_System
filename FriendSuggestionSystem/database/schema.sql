-- schema.sql
-- The structure of the database (social.db). The program creates these two
-- tables by itself the first time it runs; this file is here so you can read
-- the design, or open social.db in "DB Browser for SQLite" and compare.

-- Every user (a vertex of the graph).
CREATE TABLE IF NOT EXISTS users (
    user_id INTEGER PRIMARY KEY,      -- a number given automatically: 1, 2, 3, ...
    name    TEXT UNIQUE NOT NULL      -- the user's name (no two users share a name)
);

-- Every friendship (an edge of the graph). One row = one friendship.
CREATE TABLE IF NOT EXISTS friendships (
    user1_id INTEGER NOT NULL,        -- one friend  (a user_id from the users table)
    user2_id INTEGER NOT NULL,        -- the other friend
    PRIMARY KEY (user1_id, user2_id)  -- the same pair cannot be stored twice
);

-- Handy queries to try:
--   SELECT * FROM users;
--   SELECT a.name, b.name FROM friendships f
--       JOIN users a ON a.user_id = f.user1_id
--       JOIN users b ON b.user_id = f.user2_id;
