/*
In 12.sql, write a SQL query to list the titles of all movies in which both Bradley Cooper and Jennifer Lawrence starred.
    Your query should output a table with a single column for the title of each movie.
*/
/*SELECT title FROM movies WHERE id IN (
    SELECT movie_id FROM stars WHERE person_id IN (
        SELECT id
        FROM people
        WHERE name = 'Bradley Cooper' OR name = 'Jennifer Lawrence'
    )
);*/
SELECT title
  FROM movies
 WHERE id IN
       (SELECT movie_id
          FROM stars
         WHERE person_id IN
               (    SELECT id
                      FROM people
                     WHERE name = 'Bradley Cooper'
                        OR name = 'Jennifer Lawrence'
                ) GROUP BY movie_id HAVING COUNT(person_id) = 2);
-- SELECT COUNT(CustomerID), Country
-- FROM Customers
-- GROUP BY Country
-- HAVING COUNT(CustomerID) > 5
/*
SELECT title FROM movies WHERE id IN (
    SELECT movie_id FROM stars WHERE person_id = (SELECT id FROM people WHERE name = 'Bradley Cooper')
    SELECT movie_id FROM stars WHERE person_id = (SELECT id FROM people WHERE name = 'Jennifer Lawrence')
    )
);
*/
