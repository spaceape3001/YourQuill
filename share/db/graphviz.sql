CREATE TABLE Graphvizs (
    id          INTEGER PRIMARY KEY,
    name        VARCHAR(255),
    dot         TEXT,
    html        TEXT,
    svg         BLOB,
    expire      INTEGER NOT NULL DEFAULT 0
);

