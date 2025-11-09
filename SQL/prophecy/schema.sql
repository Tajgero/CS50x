CREATE TABLE houses (
    id INTEGER,
    house TEXT,
    PRIMARY KEY(id)
);

CREATE TABLE assignments (
    id INTEGER,
    student TEXT,
    house TEXT,
    PRIMARY KEY(id),
    FOREIGN KEY(student) REFERENCES students(student_name)
    FOREIGN KEY(house) REFERENCES houses(house)
);
