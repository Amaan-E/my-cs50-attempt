SELECT AVG(energy) AS 'Average Energy from Drake'
  FROM songs
 WHERE artist_id =
       (SELECT id
          FROM artists
         WHERE name = 'Drake');
