"""
simuler_chaine.py - Binairo 2026, ME-213
Simule hors LabVIEW la chaine image -> cases -> OCR -> matrice, pour prevoir
ce que BinairoSolver.vi doit afficher avant de passer sur la VM.

Modele (le meme que les VIs) :
  - LireImage       : pixel noir si 0.299 R + 0.587 G + 0.114 B < 128
                      (seuil mesure sur Cell0/1/Empty.bin du professeur)
  - ComputeRowsCols : ligne et colonne d'analyse a bord + 10 pixels,
                      traits = suites de pixels noirs, cases = traits - 1
  - ComputeCellRect : case juste a l'interieur des traits
  - EcrireCellule   : Cell.bin = hauteur, largeur (U32 little-endian) + pixels
  - OCR             : le vrai programme C, seuils 88 / 90 / 90

Utilisation :
  python3 simuler_chaine.py <dossier des PNG> <executable OCR> <dossier de travail> [image.png ...]
Sans nom d'image, toutes les images .png du dossier sont traitees.
"""
import os
import struct
import subprocess
import sys

import numpy as np
from PIL import Image

SEUILS = ("88", "90", "90")


def suites_noires(bits):
    """Debut (inclus) et fin (exclue) de chaque suite de pixels noirs."""
    b = np.concatenate(([False], bits, [False])).astype(np.int8)
    d = np.diff(b)
    return list(np.flatnonzero(d == 1)), list(np.flatnonzero(d == -1))


def simuler(png, ocr, travail):
    try:
        im = Image.open(png).convert("RGBA")
    except Exception as e:  # equivalent de l'erreur de Read PNG File
        return {"statut": "Read PNG File : " + type(e).__name__}
    fond = Image.new("RGBA", im.size, (255, 255, 255, 255))
    rgb = np.asarray(Image.alpha_composite(fond, im).convert("RGB")).astype(float)
    noir = rgb @ np.array([0.299, 0.587, 0.114]) < 128
    H, W = noir.shape
    res = {"taille": (W, H)}
    if not (32 <= W <= 4096 and 32 <= H <= 4096):
        res["statut"] = "-6102 image hors 32..4096"
        return res
    lignes = np.flatnonzero(noir.any(axis=1))
    cols = np.flatnonzero(noir.any(axis=0))
    if len(lignes) == 0:
        res["statut"] = "-6104 aucun pixel noir"
        return res
    y, x = lignes[0] + 10, cols[0] + 10
    if y >= H or x >= W:
        res["statut"] = "-6103 lignes d'analyse hors de l'image"
        return res
    dX, fX = suites_noires(noir[y, :])
    dY, fY = suites_noires(noir[:, x])
    ncol, nlig = len(dX) - 1, len(dY) - 1
    res.update(lignes=nlig, colonnes=ncol, traitsX=list(zip(dX, fX)), traitsY=list(zip(dY, fY)))
    if nlig != ncol or ncol < 2 or ncol % 2:
        res["statut"] = "-6105 pas un Binairo (%d lignes, %d colonnes)" % (nlig, ncol)
        return res
    largeurs = [dX[c + 1] - fX[c] for c in range(ncol)]
    hauteurs = [dY[l + 1] - fY[l] for l in range(nlig)]
    res["cases_px"] = tuple(int(v) for v in (min(largeurs), max(largeurs), min(hauteurs), max(hauteurs)))
    if min(largeurs + hauteurs) < 50 or max(largeurs + hauteurs) > 1000:
        res["statut"] = "-6106 case hors 50..1000 pixels"
        return res
    M, messages, pct = [], [], []
    cellbin = os.path.join(travail, "Cell.bin")
    cellval = os.path.join(travail, "CellValue.txt")
    for l in range(nlig):
        ligne = []
        for c in range(ncol):
            case = noir[fY[l]:dY[l + 1], fX[c]:dX[c + 1]]
            h, w = case.shape
            with open(cellbin, "wb") as f:
                f.write(struct.pack("<II", h, w))
                f.write(case.astype(np.uint8).tobytes())
            if os.path.exists(cellval):
                os.remove(cellval)
            p = subprocess.run([ocr, cellbin, *SEUILS], capture_output=True, text=True, cwd=travail)
            if p.stderr.strip():
                messages.append("ligne %d, colonne %d : %s" % (l, c, p.stderr.strip()))
            if p.returncode != 0:
                res.update(statut="-7006 OCR code %d a la ligne %d, colonne %d" % (p.returncode, l, c),
                           matrice=M + [ligne], messages=messages)
                return res
            texte = open(os.path.join(travail, "CellValue.txt")).read()
            symbole = texte.split("'")[1]
            pct.append((symbole, float(texte.split(", ")[1].rstrip("%\n"))))
            ligne.append({"0": "0", "1": "1", "-1": "NaN"}[symbole])
        M.append(ligne)
    res.update(statut="OK", matrice=M, messages=messages,
               chiffre_min=min([p for s, p in pct if s != "-1"], default=None),
               vide_min=min([p for s, p in pct if s == "-1"], default=None))
    return res


def main():
    dossier, ocr, travail = sys.argv[1], os.path.abspath(sys.argv[2]), sys.argv[3]
    noms = sys.argv[4:] or sorted(f for f in os.listdir(dossier) if f.lower().endswith(".png"))
    for nom in noms:
        r = simuler(os.path.join(dossier, nom), ocr, travail)
        print("=" * 70)
        print(nom, r.get("taille", ""), "->", r["statut"])
        if "lignes" in r:
            print("  grille %d x %d, cases (largeur min-max, hauteur min-max) = %s"
                  % (r["lignes"], r["colonnes"], r.get("cases_px", "-")))
        if r.get("chiffre_min") is not None or r.get("vide_min") is not None:
            print("  pire chiffre reconnu : %s %%, pire case vide : %s %%" % (r["chiffre_min"], r["vide_min"]))
        for m in r.get("messages", []):
            print("  stderr", m)
        for ligne in r.get("matrice", []):
            print("   ", " ".join("%3s" % v for v in ligne))


if __name__ == "__main__":
    main()
