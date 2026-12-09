#!/bin/sh
# md_en_pdf.sh - Binairo 2026 : Markdown -> PDF A4 (pandoc + Chrome headless)
# Utilisation : sh temp/outils/md_en_pdf.sh temp/docs/Documentation_projet.md
set -e
md="$1"; pdf="${md%.md}.pdf"; html="${TMPDIR:-/tmp}/md_en_pdf_$$.html"
css='@page{size:A4;margin:14mm 15mm}
body{font:10pt/1.38 Helvetica,Arial,sans-serif;color:#1b1b1b;max-width:none;margin:0}
h1.title{font-size:17pt;text-align:center;margin:0 0 8px}
h2{font-size:11.5pt;margin:11px 0 4px;border-bottom:1px solid #bbb;padding-bottom:1px;break-after:avoid}
p,ul,ol{margin:3px 0} li{margin:1px 0}
table{border-collapse:collapse;width:100%;margin:4px 0;font-size:9.2pt}
td,th{border:1px solid #bbb;padding:2px 5px;vertical-align:top;text-align:left}
thead th{background:#eee} tr{break-inside:avoid}
code{font:8.8pt Menlo,Consolas,monospace;background:#f3f3f3;padding:0 2px}
blockquote{margin:0 0 8px;padding:6px 10px;border:2px solid #e0a800;background:#fff7d6}
strong.todo{background:#ffe066}'
pandoc "$md" -s -f markdown -t html5 --metadata pagetitle="$(basename "$md" .md)" \
  -V "header-includes=<style>$css</style>" -o "$html"
sed -i '' 's/<strong>À COMPLÉTER/<strong class="todo">À COMPLÉTER/g' "$html"
"/Applications/Google Chrome.app/Contents/MacOS/Google Chrome" --headless --disable-gpu \
  --no-pdf-header-footer --print-to-pdf="$pdf" "file://$html" 2>/dev/null
rm -f "$html"
echo "$pdf"
