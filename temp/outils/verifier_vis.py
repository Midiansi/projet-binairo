"""
verifier_vis.py - Binairo 2026, ME-213
Partie H de la recette : controle des VIs SANS LabVIEW.

Lit les fichiers .vi / .ctl (format RSRC de LabVIEW), decompresse les
diagrammes et faces avant, et verifie les fiches L1 a L13 :
textes, etiquettes, codes d'erreur, descriptions, icones, version.
L5 (condition de LireCase), L12 (valeurs par defaut) et L15 (MATLAB pas
lance si "Solve with Matlab" est decoche) ne se lisent pas dans les fichiers :
ils sont verifies par les tests T16, T15 et T12.

Utilisation :
  python3 verifier_vis.py <dossier des VIs> [--version 25]
  --version 25 : version attendue apres la fiche L13 (25 = LabVIEW 2025).
Code de retour : 0 si tout est bon, 1 sinon.
"""
import hashlib
import os
import re
import struct
import sys
import zlib

AUTEURS = b"Auteurs : Louis Pedelaborde, Romeo Mugnier de Almeida, Raphael Pical"

VIS = ["BinairoSolver", "LireImage", "ComputeRowsCols", "EtendueNoire", "IntervallesNoirs",
       "ComputeCellRect", "LireCase", "EcrireCellule", "CommandeOCR", "AnalyserResultatOCR",
       "GenererScript", "LancerMatlab", "VerifierPDF", "SupprimerResultat", "ErreurSi",
       "LireTexte", "EcrireTexte", "TexteCheminValide", "TestComputeRowsCols", "TestGeometrie"]

# Fiche L6 : (VI, nouveau code, nouveau message ou None si le message ne change pas)
CODES = [
    ("LireImage", -6101, "Dimensions du PNG invalides (32 a 4096 pixels)."),
    ("ComputeRowsCols", -6102, "Dimensions d'image hors de 32 a 4096 pixels."),
    ("ComputeRowsCols", -6103, "Lignes d'analyse (bord + 10 pixels) hors de l'image."),
    ("EtendueNoire", -6104, "Aucun pixel noir sur la ligne examinee."),
    ("ComputeRowsCols", -6105, "Pas un Binairo : il faut autant de lignes que de colonnes, en nombre pair."),
    ("ComputeRowsCols", -6106, "Grille irreguliere : une case mesure moins de 50 ou plus de 1000 pixels."),
    ("ComputeCellRect", -6107, "Rectangle de case invalide : trait de moins de 1 pixel ou case hors de 50 a 1000 pixels."),
    ("ComputeCellRect", -6108, "Indice de case hors de la grille."),
    ("SupprimerResultat", -7002, None),
    ("EcrireCellule", -7003, "Case hors de 50 a 1000 pixels : Cell.bin non ecrit."),
    ("CommandeOCR", -7004, "Les trois seuils doivent etre des entiers de 1 a 99."),
    ("AnalyserResultatOCR", -7005, "CellValue.txt : symbole autre que 0, 1 ou -1."),
    ("LireCase", -7006, None),
    ("VerifierPDF", -7007, None),
    ("LancerMatlab", -7008, None),
    ("LancerMatlab", -7009, "Executable MATLAB : choisir le fichier matlab.exe (sans guillemet ni caractere de controle)."),
    ("BinairoSolver", -7010, "Choisir un fichier .png (chemin vide ou avec un caractere interdit)."),
    ("BinairoSolver", -7011, "OCR.exe introuvable dans le dossier de BinairoSolver.vi."),
    ("AnalyserResultatOCR", -7012, "CellValue.txt : ligne trop courte."),
    ("AnalyserResultatOCR", -7013, "CellValue.txt : fin de ligne manquante."),
    ("AnalyserResultatOCR", -7014, "CellValue.txt : format ou pourcentage invalide."),
    ("LancerMatlab", -7015, "Dossier d'execution vide ou contenant un guillemet ou un caractere de controle."),
]

ANCIENS_CODES = [6101, 6102, 6103, 6104, 7002, 7003, 7004, 7005, 7006, 7007, 7008, 7009, 7010]

# Fiche L7 : (VI, ancienne etiquette, nouvelle etiquette)
ETIQUETTES = [
    ("CommandeOCR", "COmmande", "Commande"),
    ("CommandeOCR", "verif si dnas interval", "verif. dans [1..99]"),
    ("CommandeOCR", "verif si entier", "verif. entier"),
    ("CommandeOCR", "erreur si not= true", "erreur si un seuil est invalide"),
    ("LireCase", "seuils oCR", "Seuils"),
    ("LireCase", "Diagnostic ", "Diagnostic"),
    ("LireCase", "Dossier ", "Dossier"),
    ("ComputeCellRect", "epeseur des traits", "epaisseur des traits"),
    ("ComputeCellRect", "trait doit mesurer au moins 1p", "un trait doit mesurer au moins 1 pixel"),
    ("ComputeCellRect", "Error in ", "error in"),
    ("ComputeCellRect", "Error out", "error out"),
    ("EtendueNoire", "erreurSI", "erreur si aucun pixel noir"),
    ("LireImage", "Hauteur ", "Hauteur"),
    ("LireImage", "hauteur ", "hauteur"),
    ("EcrireCellule", "hauteur ", "hauteur"),
    ("AnalyserResultatOCR", "longueur -\\n", "longueur - 1"),
]

# Fiche L9 : debut des commentaires a trouver
COMMENTAIRES = [
    ("BinairoSolver", "Projet Binairo 2026 - ME-213"),
    ("BinairoSolver", "Dossier d'execution = dossier de BinairoSolver.vi"),
    ("BinairoSolver", "Refuse un chemin vide ou qui ne finit pas par .png"),
    ("BinairoSolver", "Lecture du PNG, conversion noir/blanc"),
    ("BinairoSolver", "Supprime l'ancien solve.m et l'ancien PDF"),
    ("BinairoSolver", "Verifie qu'OCR.exe est present"),
    ("BinairoSolver", "Pour chaque ligne puis chaque colonne"),
    ("BinairoSolver", "Ecrit solve.m, lance MATLAB"),
    ("EcrireCellule", "En-tete : hauteur puis largeur"),
    ("AnalyserResultatOCR", "%.; impose le point decimal"),
    ("ComputeCellRect", "Case decoupee juste a l'interieur des traits"),
    ("LireCase", "Seul un code de retour non nul est une erreur"),
]


def lire_blocs(chemin):
    """Blocs d'un fichier RSRC : {'BDHb': [donnees, ...], ...}"""
    d = open(chemin, "rb").read()
    if d[:6] != b"RSRC\r\n":
        raise ValueError("pas un fichier LabVIEW")
    roff, _, doff, _ = struct.unpack(">IIII", d[16:32])
    bioff = struct.unpack(">I", d[roff + 44:roff + 48])[0]
    liste = roff + bioff
    nb = struct.unpack(">I", d[liste:liste + 4])[0] + 1
    blocs = {}
    for k in range(nb):
        nom, nsec, off = struct.unpack(">4sII", d[liste + 4 + 12 * k:liste + 16 + 12 * k])
        for s in range(nsec + 1):
            q = liste + off + 20 * s
            dataoff = struct.unpack(">I", d[q + 12:q + 16])[0]
            taille = struct.unpack(">I", d[doff + dataoff:doff + dataoff + 4])[0]
            brut = d[doff + dataoff + 4:doff + dataoff + 4 + taille]
            try:
                brut = zlib.decompress(brut[4:])
            except zlib.error:
                pass
            blocs.setdefault(nom.decode("latin1"), []).append(brut)
    return blocs


class VI:
    def __init__(self, chemin):
        self.nom = os.path.splitext(os.path.basename(chemin))[0]
        self.blocs = lire_blocs(chemin)
        self.diagramme = b"".join(self.blocs.get("BDHb", []))
        self.face = b"".join(self.blocs.get("FPHb", []))
        self.types = b"".join(self.blocs.get("VCTP", []))
        self.description = b"".join(self.blocs.get("STRG", []))
        self.tout = self.diagramme + self.face + self.types + self.description
        v = self.blocs["vers"][0]
        self.version = (int("%x" % v[0]), v[1] >> 4)  # (26, 3) = LabVIEW 2026 Q3

    def contient(self, texte):
        return texte.encode("latin1") in self.tout

    def etiquette(self, texte):
        """Etiquette exacte (chaine Pascal : longueur puis texte, suivie d'un octet non texte)."""
        t = texte.encode("latin1")
        motif = re.escape(bytes([len(t)]) + t) + rb"(?![ -~])"
        return re.search(motif, self.face + self.diagramme + self.types) is not None

    def ancienne_etiquette(self, texte):
        """Etiquette qui commence par ce texte (l'ancienne peut finir par une espace)."""
        motif = rb'"[\x01-\xff]' + re.escape(texte.encode("latin1"))
        return re.search(motif, self.face + self.diagramme + self.types) is not None

    def code(self, n):
        return struct.pack(">i", n) in self.diagramme

    def codes_positifs(self):
        """Anciens codes d'erreur encore positifs (constantes I32 du diagramme)."""
        return [n for n in ANCIENS_CODES if struct.pack(">i", n) in self.diagramme]

    def accents(self):
        """Textes contenant une lettre accentuee (UTF-8) au milieu de lettres ASCII."""
        return [m.group(0).decode("utf-8", "replace")
                for m in re.finditer(rb"[A-Za-z ]{2,}(?:\xc3[\x80-\xbf][A-Za-z ]*)+", self.tout)]


def main():
    dossier = sys.argv[1] if len(sys.argv) > 1 else "."
    version_attendue = int(sys.argv[sys.argv.index("--version") + 1]) if "--version" in sys.argv else None
    vis = {}
    for f in sorted(os.listdir(dossier)):
        if f.endswith((".vi", ".ctl")):
            vis[os.path.splitext(f)[0]] = VI(os.path.join(dossier, f))
    resultats = []

    def note(fiche, ok, texte):
        resultats.append((fiche, ok, texte))

    manquants = [n for n in VIS if n not in vis]
    note("E1", not manquants, "les 20 VIs sont presents" if not manquants else "VIs absents : " + ", ".join(manquants))

    # L13 : version d'enregistrement
    versions = sorted({v.version for v in vis.values()})
    texte = "version d'enregistrement : " + ", ".join("LabVIEW 20%d Q%d" % v for v in versions)
    if version_attendue is None:
        note("L13", len(versions) == 1, texte + " (option --version 25 pour exiger 2025)")
    else:
        note("L13", versions and all(v[0] == version_attendue for v in versions), texte)

    # L1
    restes = [n for n, v in vis.items() if v.contient("LanceurFourni") or v.contient("Lanceur Fourni")]
    note("L1", not restes, "bouton Lanceur fourni supprime" if not restes else "encore dans : " + ", ".join(restes))

    # L2
    s = vis.get("SeuilsOCR")
    if s:
        ok = all(s.etiquette(t) for t in ("vide", "zero", "un")) and not re.search(rb"(vide|zero)\n", s.face + s.types)
        note("L2", ok, "seuils nommes vide, zero, un" if ok else "SeuilsOCR.ctl : noms avec retours a la ligne")
    b = vis.get("BinairoSolver")
    if b:
        ok = b.contient("Solve with Matlab") and b.contient("Open pdf")
        note("L2", ok, "captions Solve with Matlab / Open pdf" if ok else "captions Solve with Matlab / Open pdf absentes")

    # L3 : aucun texte accentue
    acc = {n: v.accents() for n, v in vis.items() if v.accents()}
    note("L3", not acc, "aucun texte accentue" if not acc else
         "; ".join("%s : %s" % (n, " | ".join(a[:2])) for n, a in acc.items()))

    # L4
    c = vis.get("CommandeOCR")
    if c:
        ok = c.contient("OCR.exe") and not c.contient("Ocr.exe")
        note("L4", ok, "CommandeOCR utilise OCR.exe" if ok else "CommandeOCR contient encore Ocr.exe")
    if b:
        ok = b.code(-7011) and b.contient("OCR.exe introuvable")
        note("L4", ok, "verification d'OCR.exe (-7011) dans BinairoSolver" if ok else "pas de verification -7011 dans BinairoSolver")

    note("L5", None, "condition de LireCase : a verifier avec le test T16 (seuils 1/1/1)")

    # L6
    absents = []
    for nom, code, message in CODES:
        v = vis.get(nom)
        if v is None or not v.code(code) or (message and not v.contient(message)):
            absents.append("%s %d" % (nom, code))
    note("L6", not absents, "les 22 codes et messages" if not absents else
         "%d/22 manquants : %s" % (len(absents), ", ".join(absents)))
    positifs = {n: v.codes_positifs() for n, v in vis.items() if v.codes_positifs()}
    note("L6", not positifs, "plus aucun ancien code positif" if not positifs else
         "codes encore positifs : " + "; ".join("%s %s" % (n, p) for n, p in positifs.items()))

    # L7
    restes = [("%s '%s'" % (n, a.replace("\n", "\\n"))) for n, a, _ in ETIQUETTES if n in vis and vis[n].ancienne_etiquette(a)]
    note("L7", not restes, "etiquettes corrigees" if not restes else "encore : " + ", ".join(restes))

    # L8
    sans = [n for n in VIS if n in vis and AUTEURS not in vis[n].description]
    note("L8", not sans, "description + auteurs dans les 20 VIs" if not sans else
         "%d VIs sans description/auteurs : %s" % (len(sans), ", ".join(sans)))

    # L9
    absents = ["%s '%s...'" % (n, t[:25]) for n, t in COMMENTAIRES if n not in vis or not vis[n].contient(t)]
    sans_err = [n for n in VIS if n in vis and n != "BinairoSolver" and not vis[n].contient("Erreur en entree")]
    note("L9", not absents, "commentaires principaux" if not absents else
         "%d/%d manquants : %s" % (len(absents), len(COMMENTAIRES), ", ".join(absents)))
    note("L9", not sans_err, "commentaire 'Erreur en entree' partout" if not sans_err else
         "'Erreur en entree' absent de %d VIs (normal si le VI n'a pas de cas Error)" % len(sans_err))

    # L10 : icones toutes differentes
    groupes = {}
    for n in VIS:
        if n in vis and "icl8" in vis[n].blocs:
            groupes.setdefault(hashlib.md5(vis[n].blocs["icl8"][0]).hexdigest(), []).append(n)
    doubles = [g for g in groupes.values() if len(g) > 1]
    note("L10", not doubles, "20 icones differentes" if not doubles else
         "icones identiques : " + " ; ".join(", ".join(g) for g in doubles))

    note("L12", None, "valeurs par defaut 88/90/90 et chemins vides : a verifier avec le test T15")

    # Addendum slide 7 : aucun chemin absolu enregistre
    absolus = [n for n, v in vis.items() if re.search(rb"/Users/|\\Users\\|[A-Z]:\\\\|Macintosh HD", v.tout)]
    note("E1", not absolus, "aucun chemin absolu enregistre" if not absolus else "chemin absolu dans : " + ", ".join(absolus))

    # L14 (facultatif)
    g = vis.get("GenererScript")
    if g:
        note("L14", None, "solve.m sans 'if true' (facultatif) : " + ("pas fait" if g.contient("if %s") else "fait"))

    note("L15", None, "MATLAB pas lance si Solve with Matlab est decoche : a verifier avec le test T12")

    largeur = max(len(t) for _, _, t in resultats)
    print("Controle des VIs du dossier", os.path.abspath(dossier))
    print("-" * min(largeur + 16, 110))
    for fiche, ok, texte in resultats:
        etat = "OK     " if ok else ("A TESTER" if ok is None else "A FAIRE")
        print("%-4s %-8s %s" % (fiche, etat, texte))
    return 0 if all(ok is not False for _, ok, _ in resultats) else 1


if __name__ == "__main__":
    sys.exit(main())
