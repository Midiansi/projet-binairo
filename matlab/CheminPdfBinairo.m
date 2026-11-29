function cheminPdf = CheminPdfBinairo(fichier)
% Projet Binairo 2026 - ME-213
% Auteurs : Louis Pedelaborde, Romeo Mugnier de Almeida, Raphael Pical
% Nom du PDF a partir du nom du PNG : Binairo_XXX.png -> Binairo_XXX.pdf
% (on remplace les 4 derniers caracteres ".png" par ".pdf").
cheminPdf = [fichier(1:end-4) '.pdf'];
end
