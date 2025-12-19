-- Keep a log of any SQL queries you execute as you solve the mystery.
.tables
.schema
/* I should start by looking at crime reports on the day of occurence. */
SELECT *
  FROM crime_scene_reports
 WHERE year = '2024'
   AND month ='7'
   AND day = '28'
   AND street = 'Humphrey Street';

/* The crime report mentions Bakery and interviews. */
/* Crime report mentions bakery around 10:15 am. */
/* Interviews. */
SELECT *
  FROM interviews
 WHERE year = '2024'
   AND month ='7'
   AND day = '28';

SELECT *
  FROM interviews
 WHERE id > 160
   AND id <= 163;
/*
+-----+---------+------+-------+-----+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
| id  |  name   | year | month | day |                                                                                                                                                     transcript                                                                                                                                                      |
+-----+---------+------+-------+-----+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
| 161 | Ruth    | 2024 | 7     | 28  | Sometime within ten minutes of the theft, I saw the thief get into a car in the bakery parking lot and drive away. If you have security footage from the bakery parking lot, you might want to look for cars that left the parking lot in that time frame.                                                          |
| 162 | Eugene  | 2024 | 7     | 28  | I don't know the thief's name, but it was someone I recognized. Earlier this morning, before I arrived at Emma's bakery, I was walking by the ATM on Leggett Street and saw the thief there withdrawing some money.                                                                                                 |
| 163 | Raymond | 2024 | 7     | 28  | As the thief was leaving the bakery, they called someone who talked to them for less than a minute. In the call, I heard the thief say that they were planning to take the earliest flight out of Fiftyville tomorrow. The thief then asked the person on the other end of the phone to purchase the flight ticket. |
+-----+---------+------+-------+-----+---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------+
*/
/* People present on the day of crime between the time interval. */
SELECT name
  FROM people
 WHERE people.license_plate IN
       (SELECT license_plate
          FROM bakery_security_logs
         WHERE year = 2024
           AND month = 7
           AND day = 28
           AND hour = 10
           AND minute > 15 -- ten minute time frame (10:15 - 10:25) from witness description.
           AND minute < 25);

/* People who drew money from Leggett Street on the day. */
SELECT person_id
  FROM bank_accounts
 WHERE account_number IN
       (SELECT account_number
          FROM atm_transactions
         WHERE account_number IN
               (SELECT account_number
                  FROM bank_accounts
                 WHERE person_id IN
                       (SELECT id
                          FROM people
                         WHERE name IN
                               (SELECT name
                                  FROM people
                                 WHERE people.license_plate IN
                                       (SELECT license_plate
                                          FROM bakery_security_logs
                                         WHERE year = 2024
                                           AND month = 7
                                           AND day = 28
                                           AND hour = 10
                                           AND minute > 15
                                           AND minute < 25
                                        )
                                )
                        )
                )AND year = '2024'
                 AND month ='7'
                 AND day = '28'
                 AND atm_location LIKE 'Leggett%');

/* People who called others */
SELECT passport_number
  FROM people
 WHERE id IN
       (SELECT person_id
          FROM bank_accounts
         WHERE account_number IN
               (SELECT account_number
                  FROM atm_transactions
                 WHERE account_number IN
                       (SELECT account_number
                          FROM bank_accounts
                         WHERE person_id IN
                               (SELECT id
                                  FROM people
                                 WHERE name IN
                                       (SELECT name
                                          FROM people
                                         WHERE people.license_plate IN
                                               (SELECT license_plate
                                                  FROM bakery_security_logs
                                                 WHERE year = 2024
                                                   AND month = 7
                                                   AND day = 28
                                                   AND hour = 10
                                                   AND minute > 15
                                                   AND minute < 25
                                                )
                                        )
                                )
                        ) AND year = '2024'
                          AND month ='7'
                          AND day = '28'
                          AND atm_location LIKE 'Leggett%'
                )
        );

SELECT flights.id, passport_number
  FROM passengers
  JOIN flights
    ON flight_id = id
 WHERE passport_number IN (
        SELECT passport_number
        FROM people
        WHERE id IN (
            SELECT person_id
            FROM bank_accounts
            WHERE account_number IN (
                SELECT account_number
                FROM atm_transactions
                WHERE account_number IN (
                    SELECT account_number
                    FROM bank_accounts
                    WHERE person_id IN (
                        SELECT id
                        FROM people
                        WHERE name IN (
                            SELECT name
                            FROM people
                            WHERE license_plate IN (
                                SELECT license_plate
                                FROM bakery_security_logs
                                WHERE year = 2024
                                AND month = 7
                                AND day = 28
                                AND hour = 10
                                AND minute > 15
                                AND minute < 25
                            )
                        )
                    )
                )
                AND year = 2024
                AND month = 7
                AND day = 28
                AND atm_location LIKE 'Leggett%'
            )
        )
    )
AND origin_airport_id = (
    SELECT id
    FROM airports
    WHERE city LIKE 'Fiftyville%'
)
AND year = 2024
AND day = 29;


/* Earliest Flight */
SELECT flights.id, city, day, hour
  FROM airports
  JOIN flights
    ON airports.id = flights.destination_airport_id
 WHERE airports.id IN
       (SELECT destination_airport_id
          FROM flights
         WHERE year = '2024'
           AND month ='7'
           AND day = '29'
         ORDER BY hour
         )
     AND year = '2024'
     AND month ='7'
     AND day = '29'
ORDER BY day, hour ASC; -- Could have combined previous and this query but it was getting too long.
/* New York City 36, Earliest flight from 29 following witness description. */
/* 36 was travelled by */
SELECT phone_number
  FROM people
 WHERE passport_number = '5773159633'
    OR passport_number = '8496433585';

/*  They called */
SELECT *
  FROM phone_calls
 WHERE year = '2024'
   AND month ='7'
   AND day = '28'
   AND caller IN
       (SELECT phone_number
          FROM people
         WHERE passport_number = '5773159633'
            OR passport_number = '8496433585');

/* only (367) 555-5533 called on 28 and talked to (375) 555-8161 for less than a minute from witness description. */

SELECT name
  FROM people
 WHERE phone_number = '(375) 555-8161'; -- Robin, Accomplice.

SELECT name
  FROM people
 WHERE phone_number = '(367) 555-5533'; -- Bruce, Thief.


