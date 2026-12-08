#!/usr/bin/env python3
"""
builds the notebook pdf from every .cpp / .sh / .md-less source in the repo
usage: python3 pdf/build.py [--compact] [--out NAME]
    --compact : run each file through clang-format (pdf/compact.clang-format) first
format (Chennai 2026 rules): A4, one side, margins 2.54 cm, Times 12 pt,
page number top right, university + team name top left, at most 25 pages
"""
import subprocess, sys, pathlib, shutil

UNIVERSITY = "UNIVERSITY NAME"   # TODO
TEAM = "TEAM NAME"               # TODO

root = pathlib.Path(__file__).resolve().parent.parent
out = root / "pdf" / "out"
out.mkdir(exist_ok=True)
compact = "--compact" in sys.argv
name = sys.argv[sys.argv.index("--out") + 1] if "--out" in sys.argv else ("notebook_compact" if compact else "notebook")

files = sorted(p for p in root.rglob("*") if p.suffix in (".cpp", ".sh") and "pdf" not in p.relative_to(root).parts)

def source(p):
    if compact and p.suffix == ".cpp":
        return subprocess.run(["clang-format", f"--style=file:{root / 'pdf' / 'compact.clang-format'}", str(p)],
                              capture_output=True, text=True, check=True).stdout
    return p.read_text()

tex = [r"""\documentclass[12pt,a4paper,twocolumn]{article}
\usepackage[margin=2.54cm,headsep=0.4cm]{geometry}
\usepackage{fontspec}
\setmainfont{TeX Gyre TermesX}
\usepackage{fancyhdr,listings}
\pagestyle{fancy}\fancyhf{}
\fancyhead[L]{""" + UNIVERSITY + " --- " + TEAM + r"""}
\fancyhead[R]{\thepage}
\renewcommand{\headrulewidth}{0pt}
\setlength{\columnsep}{0.5cm}
\setlength{\parindent}{0pt}
\lstset{basicstyle=\rmfamily\fontsize{12pt}{12.4pt}\selectfont,columns=fullflexible,keepspaces=true,
breaklines=true,breakatwhitespace=false,tabsize=2,showstringspaces=false,
aboveskip=2pt,belowskip=2pt,literate={~}{{\textasciitilde}}1 {^}{{\textasciicircum}}1}
\begin{document}
"""]
total = 0
for p in files:
    src = source(p).rstrip("\n")
    total += src.count("\n") + 1
    title = str(p.relative_to(root).with_suffix("")).replace("_", r"\_")
    tex.append(r"\textbf{" + title + "}\n" + r"\begin{lstlisting}" + "\n" + src + "\n" + r"\end{lstlisting}" + "\n")
tex.append(r"\end{document}")
(out / f"{name}.tex").write_text("\n".join(tex))
r = subprocess.run(["xelatex", "-interaction=nonstopmode", "-halt-on-error", f"{name}.tex"], cwd=out, capture_output=True, text=True)
if r.returncode != 0:
    print(r.stdout[-3000:]); sys.exit(1)
pages = subprocess.run(["pdfinfo", str(out / f"{name}.pdf")], capture_output=True, text=True).stdout
pages = [l for l in pages.splitlines() if l.startswith("Pages")][0].split()[1]
print(f"{name}.pdf: {len(files)} files, {total} source lines, {pages} pages")
