function ok = GrilleBinairoValide(grille)
% Projet Binairo 2026 - ME-213
% Auteurs : Louis Pedelaborde, Romeo Mugnier de Almeida, Raphael Pical
% Verifier que la grille (complete ou non) respecte les regles du Binairo :
%   - au plus n/2 zeros et n/2 uns par ligne et par colonne
%   - jamais trois valeurs identiques qui se suivent
%   - pas deux lignes completes identiques, ni deux colonnes
% Les cases vides (NaN) ne sont egales a rien.
n = size(grille, 1);

% Format : matrice carree d'au moins 2 x 2, qui ne contient que 0, 1 ou NaN.
% (Une taille impaire passe ce test mais n'a jamais de solution : une ligne
%  ne peut pas avoir autant de 0 que de 1.)
if n < 2 || size(grille, 2) ~= n || any(~isnan(grille(:)) & grille(:) ~= 0 & grille(:) ~= 1)
    ok = false;
    return
end

% Nombre de 0 et de 1 par colonne (sum) et par ligne (sum sur la dimension 2)
comptesOk = ~any(sum(grille == 0) > n/2) && ~any(sum(grille == 1) > n/2) && ...
            ~any(sum(grille == 0, 2) > n/2) && ~any(sum(grille == 1, 2) > n/2);

% Trois valeurs identiques qui se suivent, dans les lignes puis dans les colonnes
troisLigne = grille(:, 1:end-2) == grille(:, 2:end-1) & grille(:, 2:end-1) == grille(:, 3:end);
troisColonne = grille(1:end-2, :) == grille(2:end-1, :) & grille(2:end-1, :) == grille(3:end, :);

ok = comptesOk && ~any(troisLigne(:)) && ~any(troisColonne(:));

% Lignes et colonnes identiques (isequal est faux s'il reste un NaN)
for i = 1:n-1
    for j = i+1:n
        if isequal(grille(i, :), grille(j, :)) || isequal(grille(:, i), grille(:, j))
            ok = false;
        end
    end
end
end
