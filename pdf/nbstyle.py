# pygments style imitating the old notebook: blue types, purple control flow, green comments, magenta numbers
from pygments.style import Style
from pygments.token import Keyword, Comment, Number, String, Name, Operator

class NotebookStyle(Style):
    name = "notebook"
    styles = {
        Comment: "#1a7f1a",
        Comment.Preproc: "#7a4a00",
        Keyword: "#8a2be2",
        Keyword.Type: "#0b5fa5",
        Keyword.Constant: "#7a7a00",
        Number: "#c2188f",
        String: "#b03a2e",
    }
