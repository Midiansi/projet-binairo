function DisplayBinairo(Original, Solution, file, feasable)
% Projet Binairo 2026 - ME-213
% Auteurs : Louis Pedelaborde, Romeo Mugnier de Almeida, Raphael Pical
% Dessiner le Binairo et l'enregistrer en PDF (Binairo_XXX.png -> Binairo_XXX.pdf).
%   Original : grille de depart (NaN = case vide)
%   Solution : grille resolue
%   file     : nom du fichier PNG, affiche en haut a gauche
%   feasable : false si le Binairo n'a pas de solution -> "== Error =="
% Chiffres de depart en noir gras, chiffres trouves en bleu gras.
n = size(Original, 1);
if ~feasable
    Solution = Original;        % pas de solution : on ne montre que la grille de depart
end

figure('Color', 'white');
hold on
axis ij                         % ligne 1 en haut, comme dans la matrice
axis equal
axis([0 n -1 n])                % une bande au-dessus de la grille pour le nom et la date
axis off

% Traits verticaux et horizontaux : une colonne par trait
traits = 0:n;
plot([traits; traits], [zeros(1, n+1); n * ones(1, n+1)], 'k');
plot([zeros(1, n+1); n * ones(1, n+1)], [traits; traits], 'k');

% Centre de chaque case
[x, y] = meshgrid((1:n) - 0.5, (1:n) - 0.5);
depart = ~isnan(Original);
trouve = isnan(Original) & ~isnan(Solution);
taille = 120 / n;
EcrireChiffre(x, y, depart & Solution == 0, 0, 'k', taille);
EcrireChiffre(x, y, depart & Solution == 1, 1, 'k', taille);
EcrireChiffre(x, y, trouve & Solution == 0, 0, 'b', taille);
EcrireChiffre(x, y, trouve & Solution == 1, 1, 'b', taille);

% Nom du fichier en haut a gauche ('none' : afficher les _ tels quels), date en haut
% a droite. Hauteurs differentes : un nom long ne peut pas recouvrir la date.
text(0, -0.7, file, 'Color', 'b', 'FontWeight', 'bold', 'Interpreter', 'none');
text(n, -0.25, char(datetime('now')), 'HorizontalAlignment', 'right');

if ~feasable
    text(n/2, n/2, '== Error ==', 'Color', 'r', 'FontWeight', 'bold', 'FontSize', 40, 'HorizontalAlignment', 'center');
end

print([file(1:end-4) '.pdf'], '-dpdf');    % Binairo_XXX.png -> Binairo_XXX.pdf
close
end

function EcrireChiffre(x, y, cases, chiffre, couleur, taille)
% Ecrire le chiffre en gras au centre des cases choisies (rien si aucune case).
if any(cases(:))
    text(x(cases), y(cases), num2str(chiffre), 'Color', couleur, 'FontWeight', 'bold', ...
         'FontSize', taille, 'HorizontalAlignment', 'center');
end
end
