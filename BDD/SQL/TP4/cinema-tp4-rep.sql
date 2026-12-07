SELECT A.attribut, B.attribut
FROM Table1 A, Table2 B
WHERE A.cle = B.cle
AND condition;

PAS OUBLIER JOINTURE


il y aura resume a utiliser le jour de l examen
1 exo de entite association
1 modele relationel
1 nrmalisation
1 requetes

SELECT R.Nom_acteur, R.Nom_Role, F.Titre
FROM Film F, Role R
WHERE F.ID_film = R.ID_film
AND R.Nom_acteur IN (SELECT Nom_Realisateur
                     FROM Film);



-- Partie 1 (Sélections simples) 
    -- 1. Les titres des films triés par ordre croissant. 
    -- 2. Nom et année de naissance des artistes nés avant 1950. 
    -- 3. Les cinémas du 12ème arrondissement. 
    -- 4. Les artistes dont le nom commencent par 'H' (commande LIKE). 
    -- 5. Quels sont les acteurs dont on ignore la date de naissance ? (Attention : cela signifie que la valeur n'existe pas). 
    -- 6. Combien de fois Bruce Willis a-t-il joué le rôle de McLane ? 
	
-- Partie 2 (Jointures) 
    -- 7. Qui a joué Tarzan (nom et prénom) ? 
    -- 8. Nom des acteurs de Vertigo. 
    -- 9. Quels films peut-on voir au Rex, et à quelle heure ? 
    -- 10. Titre des films dans lesquels a joué Woody Allen. Donner aussi le rôle. 
    -- 11. Quel metteur en scène a tourné dans ses propres films ? Donner le nom, le rôle et le titre des films.
    -- 12. Quel metteur en scène a tourné en tant qu'acteur ? Donner le nom, le rôle et le titre des films où le metteur en scène a joué. 
    -- 13. Où peut-on voir Shining ? (Nom et adresse du cinéma, horaire). 
    -- 14. Dans quels films le metteur-en-scène a-t-il le même prénom que l'un des interprètes ? (titre, nom du metteur-en-scène, nom de l'interprète). Le metteur-en-scène et l'interprète ne doivent pas être la même personne. 
    -- 15. Où peut-on voir un film avec Clint Eastwood ? (Nom et adresse du cinéma, horaire). 
    -- 16. Quel film peut-on voir dans le 12e arrondissement, dans une salle climatisée ? (Nom du cinéma, numéro de la salle, horaire, titre du film). 
    -- 17. Liste des cinémas (Adresse, Arrondissement) ayant une salle de plus de 150 places et passant un film avec Bruce Willis. 
    -- 18. Liste des cinémas (Nom, Adresse) dont TOUTES les salles ont plus de 100 places 

 -- Partie 3 (Négation , Fonctions de groupe)
    -- 19. Quels acteurs n'ont jamais mis en scène de film ? 
    -- 20. Les cinémas (nom, adresse) qui ne passent pas un film de Tarantino. 
    -- 21. Total des places dans les salles du Rex. 
    -- 22. Année du film le plus ancien et du film le plus récent. 
    -- 23. Total des places offertes par cinéma. 
    -- 24. Nom et prénom des réalisateurs, et nombre de films qu'ils ont tournés. 
    -- 25. Nom des cinémas ayant plus de 1 salle climatisée. 
    -- 26. Les artistes (nom, prénom) ayant joué au moins dans trois films depuis 1985, dont au moins un, passe à l'affiche à Paris (donner aussi le nombre de films). 
    -- 27. Le nom des cinémas qui passent tous les films de Kubrick