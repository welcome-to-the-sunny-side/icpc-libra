#!/usr/bin/env python3
"""
builds the notebook pdf from every .cpp / .sh / .md-less source in the repo
usage: python3 pdf/build.py [--compact] [--out NAME]
    --compact : run each file through clang-format (pdf/compact.clang-format) first
format (Amritapuri 2026 rules): A4, one side, margins 2.54 cm, Times 12 pt (code too),
page number top right, university + team name top left (inside the margins), at most 25 pages
"""
import subprocess, sys, pathlib
sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent))
from pygments import highlight
from pygments.lexers import CppLexer, BashLexer
from pygments.formatters import LatexFormatter
from nbstyle import NotebookStyle

UNIVERSITY = "IIIT Bangalore"
TEAM = "teamu"

# section title = file name with spaces, unless overridden here
TITLES = {
    "monoid": "segtree monoid",
    "monoid_tag": "segtree tag",
}

root = pathlib.Path(__file__).resolve().parent.parent
out = root / "pdf" / "out"
out.mkdir(exist_ok=True)
compact = "--compact" in sys.argv
name = sys.argv[sys.argv.index("--out") + 1] if "--out" in sys.argv else ("notebook_compact" if compact else "notebook")

files = sorted((p for p in root.rglob("*") if p.suffix in (".cpp", ".sh") and "pdf" not in p.relative_to(root).parts),
               key=lambda p: TITLES.get(p.stem, p.stem.replace("_", " ")))

def dedent_comments(src):
    # inside /* */ blocks, one space per indent level: comment lines then wrap far less
    out, inside = [], False
    for line in src.splitlines():
        body = line.strip()
        if inside or body.startswith("/*"):
            depth = (len(line) - len(line.lstrip(" "))) // 2
            line = " " * max(0, depth - 1) + body if not body.startswith(("/*", "*/")) else " " + body
            inside = "*/" not in body
        out.append(line)
    return "\n".join(out) + "\n"

def breakable(src):
    # a run of 30+ characters with no space cannot wrap and prints over the next column:
    # give it a space after each :: and ( (still valid C++), and after the last / of a url
    def fix(w):
        if len(w) < 30:
            return w
        if "://" in w:
            return "/ ".join(w.rsplit("/", 1))
        return w.replace("::", ":: ").replace("(", "( ")
    return "\n".join(" ".join(map(fix, line.split(" "))) for line in src.split("\n"))

def source(p):
    if compact and p.suffix == ".cpp":
        return breakable(dedent_comments(subprocess.run(["clang-format", f"--style=file:{root / 'pdf' / 'compact.clang-format'}", str(p)],
                              capture_output=True, text=True, check=True).stdout))
    return p.read_text()

fmt = LatexFormatter(style=NotebookStyle, verboptions=r"breaklines,breakindent=0.5em,breaksymbolleft={},fontsize=\fontsize{12pt}{12.6pt}\selectfont")

tex = [r"""\documentclass[12pt,a4paper,twocolumn]{article}
\usepackage[margin=2.54cm,bottom=2.7cm,headsep=0.3cm,includehead]{geometry}
\usepackage{fontspec}
\setmainfont{TeX Gyre TermesX}
% code in Times too: about 52 characters per column (ColumnLimit in compact.clang-format)
\setmonofont{TeX Gyre TermesX}
\usepackage{fancyhdr,lastpage,xcolor}
\usepackage{fvextra,amsmath}
\usepackage{unicode-math}
\setmathfont{TeX Gyre Termes Math}
\pagestyle{fancy}\fancyhf{}
\fancyhead[L]{""" + UNIVERSITY + " -- " + TEAM + r"""}
\fancyhead[R]{Page \thepage\ of \pageref{LastPage}}
\renewcommand{\headrulewidth}{0.4pt}
\setlength{\columnsep}{0.5cm}
\setlength{\columnseprule}{0.4pt}
\setlength{\parindent}{0pt}
""" + fmt.get_style_defs() + r"""
\newcounter{sec}
\newcommand{\sect}[1]{\stepcounter{sec}\vspace{4pt}{\large\textbf{\thesec\quad #1}}\par\vspace{1pt}}
\begin{document}
"""]
total = 0
for p in files:
    src = source(p).rstrip("\n")
    total += src.count("\n") + 1
    title = TITLES.get(p.stem, p.stem.replace("_", " ")).replace("_", r"\_")
    lexer = BashLexer() if p.suffix == ".sh" else CppLexer()
    tex.append(r"\sect{" + title + "}\n" + highlight(src, lexer, fmt))
misc = root / "misc" / "zmisc.tex"
if misc.exists():   # typeset prose, always the last section
    tex.append(r"\sect{zmisc}" + "\n" + r"{\raggedright\setlength{\parskip}{0pt}\fvset{breaklines,breakindent=1em,breaksymbolleft={}}"
               r"\newcommand{\f}{\par\hangindent=1.6em\hangafter=1\hspace*{0.6em}\textbullet\ }"
               r"\newcommand{\g}{\par\hangindent=2.9em\hangafter=1\hspace*{1.6em}--\ }"
               r"\newcommand{\m}[1]{\par\vspace{4pt}\hangindent=1.6em\hangafter=1\textbf{#1}\ \ }"
               r"\renewcommand{\c}[1]{\texttt{#1}}"
               + "\n" + misc.read_text() + r"\par}")
tex.append(r"\end{document}")
(out / f"{name}.tex").write_text("\n".join(tex))
for _ in range(2):   # twice, for "Page x of N"
    r = subprocess.run(["xelatex", "-interaction=nonstopmode", "-halt-on-error", f"{name}.tex"],
                       cwd=out, capture_output=True, text=True)
    if r.returncode != 0:
        print(r.stdout[-3000:]); sys.exit(1)
pages = subprocess.run(["pdfinfo", str(out / f"{name}.pdf")], capture_output=True, text=True).stdout
pages = [l for l in pages.splitlines() if l.startswith("Pages")][0].split()[1]
print(f"{name}.pdf: {len(files)} files, {total} source lines, {pages} pages")

