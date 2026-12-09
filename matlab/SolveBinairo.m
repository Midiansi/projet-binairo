% SolveBinairo  solve a Binairo/Binoxxo/BinarySudoku/Takuzu/etc.
%
%   [SOLUTION, SOLVED] = SolveBinairo(PUZZLE) solve a Binairo PUZZLE reccursively
%    by 1) checking all constrains and when not sufficient
%       2) make guess [0,1] in the first empty cell and
%           continue while valid until solution is found
%           or backtrack to previous state
%
%   Rules
%     1. each cell is '0' or '1'.
%     2. never 3x '0' nor 3x '1' consecutive (rows or col)
%     3. each row/col contains the same numner of '0', '1'
%     4. each row/col are unique

%   Input
%     PUZZLE  n x n Grid of floats (n MUST be even), NaN defines empty case
%
%   Output
%     SOLUTION  grid solved or last partialy solved grid
%     SOLVED    true is a full and valid solution is found
%
%   Projet Binairo 2026 - ME-213
%   Auteurs : Louis Pedelaborde, Romeo Mugnier de Almeida, Raphael Pical
%   v. 8.9.2026/ca   en-tete fourni
%   v. 14.9.2026     premiere version
%   v. 29.11.2026    version simplifiee
%   v. 9.12.2026     grille de depart verifiee avec CheckGridOk
%

%% ------------------------------------------------------------------------------------------------------
function [grid, valid] = SolveBinairo(grid)
% Resoudre le Binairo : deductions directes, puis essai de 0 et de 1 dans la
% premiere case vide, avec un appel recursif pour chaque essai.
valid = false;
n = size(grid, 1);

% Une grille de depart qui ne respecte pas les regles n'a pas de solution
if ~CheckGridOk(grid, n)
    return
end

% 1) Remplir toutes les cases qui n'ont qu'une seule valeur possible
[grid, ok] = DirectValues(grid, n);
if ~ok
    return          % contradiction : retour en arriere
end

% 2) Plus de case vide : le Binairo est resolu
vides = find(isnan(grid));
if ~any(vides)
    valid = true;
    return
end

% 3) Deviner la premiere case vide : d'abord 0, puis 1
[r, c] = ind2sub([n n], vides(1));
if CheckValidMove(grid, r, c, 0, n)
    essai = grid;
    essai(r, c) = 0;
    [solution, valid] = SolveBinairo(essai);
end
if ~valid && CheckValidMove(grid, r, c, 1, n)
    essai = grid;
    essai(r, c) = 1;
    [solution, valid] = SolveBinairo(essai);
end
if valid
    grid = solution;
end
end

%% ------------------------------------------------------------------------------------------------------
function [grid, ok] = DirectValues(grid, n)
% Remplir les cases vides qui n'acceptent qu'une seule valeur, et recommencer
% tant que la grille change. ok = false si une case n'accepte aucune valeur.
ok = true;
change = false;
vides = find(isnan(grid))';
for k = vides
    [r, c] = ind2sub([n n], k);
    zeroPossible = CheckValidMove(grid, r, c, 0, n);
    unPossible = CheckValidMove(grid, r, c, 1, n);
    if ~zeroPossible && ~unPossible
        ok = false;
        return
    elseif zeroPossible && ~unPossible
        grid(r, c) = 0;
        change = true;
    elseif unPossible && ~zeroPossible
        grid(r, c) = 1;
        change = true;
    end
end
if change
    [grid, ok] = DirectValues(grid, n);
end
end

%% ------------------------------------------------------------------------------------------------------
function ok = CheckValidMove(grid, r, c, v, n)
% Mettre v dans la case (r, c), puis verifier la ligne r, la colonne c
% et l'unicite des lignes et colonnes.
grid(r, c) = v;
ok = CheckVectorOk(grid(r, :), n) && CheckVectorOk(grid(:, c), n) && ...
     CheckVectorUniqueOk(grid, r, c, n);
end

%% ------------------------------------------------------------------------------------------------------
function ok = CheckVectorOk(vector, n)
% Une ligne ou colonne est valide si elle a au plus n/2 zeros, au plus n/2 uns
% et jamais trois valeurs identiques qui se suivent (NaN n'est egal a rien).
troisEgaux = vector(1:end-2) == vector(2:end-1) & vector(2:end-1) == vector(3:end);
ok = sum(vector == 0) <= n/2 && sum(vector == 1) <= n/2 && ~any(troisEgaux);
end

%% ------------------------------------------------------------------------------------------------------
function ok = CheckVectorUniqueOk(grid, r, c, n)
% La ligne r et la colonne c ne doivent etre identiques a aucune autre.
% isequal est faux des qu'il y a un NaN : seules les lignes completes comptent.
ok = true;
for k = 1:n
    if k ~= r && isequal(grid(k, :), grid(r, :))
        ok = false;
    end
    if k ~= c && isequal(grid(:, k), grid(:, c))
        ok = false;
    end
end
end

%% ------------------------------------------------------------------------------------------------------
function ok = CheckGridOk(grid, n)
% Toutes les lignes et colonnes de la grille doivent etre valides et uniques.
ok = true;
for k = 1:n
    ok = ok && CheckVectorOk(grid(k, :), n) && CheckVectorOk(grid(:, k), n) && ...
         CheckVectorUniqueOk(grid, k, k, n);
end
end

%% ------------------------------------------------------------------------------------------------------
function printGrid(grid)
% Afficher la grille dans la Command Window (pour le debogage).
disp(grid);
end
