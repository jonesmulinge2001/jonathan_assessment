-- get top 3 students by score
-- if scores tie, smaller ID comes first
SELECT ID, NAME
FROM STUDENT
ORDER BY 
    SCORE DESC,  -- highest scores first
    ID ASC       -- tie-breaker
LIMIT 3;         -- only need top 3