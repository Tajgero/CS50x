-- ========== Keep a log of any SQL queries you execute as you solve the mystery. ==========


-- Find crime scene description
SELECT description FROM crime_scene_reports
WHERE day = 28 AND month = 7 AND year = 2024
AND street = 'Humphrey Street';                  -- : At 10.15am in Humphrey Street bakery, 3 witnesses mentions bakery

-- View interviews from crime day for 3 witnesses
SELECT * FROM interviews
WHERE (day, month, year) = (28, 7, 2024)
AND transcript LIKE '%bakery%';                 -- Ruth: in 10 min thief left from bakery by car
                                                -- Eugene: before arrival to Emma bakery, walked by ATM on Leggett Street saw thief withdrawing money which he recognised
                                                -- Raymond: thief left and immediately called someone for less than a minute
                                                --          and thief take earliest flight on 29.07.2024 and asked phone man to purchase ticket
-- Witnesses info
SELECT * FROM people WHERE name IN ('Ruth', 'Eugene', 'Raymond');

-- Show 29.07.2024 flights
SELECT * FROM flights WHERE
(day, month, year) = (28, 7, 2024);

-- Thief's license plate between +- 10.15 am from crime
SELECT license_plate FROM bakery_security_logs WHERE (day, month, year, hour, activity) = (28, 7, 2024, 10, 'exit') AND minute BETWEEN 15 AND 30;
-- Thief possible names which were on crime scene up to 10 minutes
SELECT name
  FROM people
 WHERE license_plate
    IN (
        SELECT license_plate
          FROM bakery_security_logs
         WHERE (day, month, year, hour, activity) = (28, 7, 2024, 10, 'exit')
           AND minute BETWEEN 15 AND 30);

-- Phone caller on that date less than minute talking
SELECT * from phone_calls WHERE (day, month, year) = (28, 7, 2024) AND duration <= 60;

-- Thief names associated with phone number when he called someone after crime
SELECT pe.id, name, caller, receiver, pe.passport_number, license_plate
  FROM people AS pe
  JOIN phone_calls AS ph
    ON pe.phone_number = ph.caller
 WHERE license_plate
    IN (
        SELECT license_plate
          FROM bakery_security_logs
         WHERE (day, month, year, hour, activity) = (28, 7, 2024, 10, 'exit')
           AND minute BETWEEN 15 AND 30)
   AND (day, month, year) = (28, 7, 2024)
   AND duration <= 60;

-- Earliest flight on 29.07.2024 with airport destination name
SELECT f.id, full_name, city, hour, minute
    FROM flights AS f
    JOIN airports AS a
        ON f.destination_airport_id = a.id
    WHERE (day, month, year) = (29, 7, 2024)
    ORDER BY hour
    LIMIT 1;

-- Check passengers passport for flight to new york city 29.07.2024 earliest
SELECT passport_number
  FROM passengers
 WHERE flight_id = (
    SELECT f.id
        FROM flights AS f
        JOIN airports AS a
            ON f.destination_airport_id = a.id
        WHERE (day, month, year) = (29, 7, 2024)
        ORDER BY hour
        LIMIT 1);



-- Thief who called AND was on plane
SELECT pe.id, name, caller, receiver, pe.passport_number, license_plate
  FROM people AS pe
  JOIN phone_calls AS ph
    ON pe.phone_number = ph.caller
 WHERE license_plate
    IN (
        SELECT license_plate
          FROM bakery_security_logs
         WHERE (day, month, year, hour, activity) = (28, 7, 2024, 10, 'exit')
           AND minute BETWEEN 15 AND 30)
   AND (day, month, year) = (28, 7, 2024)
   AND duration <= 60
   AND pe.passport_number IN (
          SELECT passport_number
            FROM passengers
           WHERE flight_id = (
                SELECT f.id
                    FROM flights AS f
                    JOIN airports AS a
                        ON f.destination_airport_id = a.id
                    WHERE (day, month, year) = (29, 7, 2024)
                    ORDER BY hour
                    LIMIT 1)
    );


-- Thief withdraw on 28.07.2024
SELECT *
  FROM atm_transactions
 WHERE (day, month, year, atm_location, transaction_type) = (28, 7, 2024, 'Leggett Street', 'withdraw');


-- Person who withdraw money on 28.07.2024
SELECT name
FROM people
WHERE id IN (
      SELECT person_id
        FROM bank_accounts
       WHERE account_number IN (
            SELECT account_number
              FROM atm_transactions
             WHERE (day, month, year, atm_location, transaction_type) = (28, 7, 2024, 'Leggett Street', 'withdraw')));



-- ANSWER: from both (Person who withdraw money on 28.07.2024) AND (Thief who called AND was on plane) -> Bruce
-- Receiver call is easier task: (375) 555-8161 -> Robin
