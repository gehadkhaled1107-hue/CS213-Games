pragma Singleton
import QtQuick

// Shared colors and font for every QML screen (80s pixel-art style, soft pastel palette).
QtObject {
    // --- original palette (kept) ---
    readonly property color roomTop: "#F7EFEA"
    readonly property color roomBottom: "#E9D9E2"
    readonly property color roseGlow: "#F3BEC6"
    readonly property color lilacGlow: "#D6C4E6"
    readonly property color stage: "#FCF8F6"
    readonly property color stageShadow: "#785662"
    readonly property color frame: "#E2C4BE"
    readonly property color ink: "#2F2930"
    readonly property color muted: "#8A7B84"
    readonly property color rose: "#A84E68"
    readonly property color roseHover: "#BA5A74"
    readonly property color rosePressed: "#8C3C54"
    readonly property color cream: "#FFF9F6"
    readonly property color pixelBrown: "#4A3238"

    // --- 8-bit additions ---
    readonly property color paper: "#FFF6F0"
    readonly property color rosePop: "#F58FA8"
    readonly property color lilacPop: "#B9A0E8"
    readonly property color lilacDeep: "#6B4FB0"
    readonly property color mint: "#9BE0C6"
    readonly property color teal: "#2E8F7A"
    readonly property color sun: "#FFD97A"
    readonly property color sky: "#A5D6F5"
    readonly property color grayCard: "#D9CDD6"
    // sunset bands for the background, top to bottom
    readonly property var bands: ["#DCCBF2", "#E4D0F1", "#EBD3EE", "#F1D6EA", "#F6D8E5", "#FADBE1", "#FDDFDD", "#FFE5DA"]

    readonly property string px: "Press Start 2P"
    readonly property string titleFamily: "Press Start 2P"
    readonly property string textFamily: "Press Start 2P"

    // One row per game: the single place with titles, badges and short rules (used by 3 screens).
    readonly property var games: [
        { id: 0,  title: "CLASSIC X-O",   glyph: "X O",   tone: rosePop,   b1: "X",    b2: "O",    info: "3x3 grid. Get three in a row to win!" },
        { id: 1,  title: "NUMERICAL",     glyph: "1 5 9", tone: sky,       b1: "ODD",  b2: "EVEN", info: "Use numbers 1-9. Make a line that adds up to 15!" },
        { id: 2,  title: "MEMORY X-O",    glyph: "?",     tone: lilacPop,  b1: "X",    b2: "O",    info: "Marks are hidden! Remember where everybody played." },
        { id: 3,  title: "FOUR IN A ROW", glyph: "",      tone: sun,       b1: "PINK", b2: "GOLD", info: "Drop discs into columns. Connect four to win!" },
        { id: 4,  title: "SUS",           glyph: "S U S", tone: mint,      b1: "S",    b2: "U",    info: "Make S-U-S in a line to score points." },
        { id: 5,  title: "MISERE X-O",    glyph: "!X",    tone: lilacPop,  b1: "X",    b2: "O",    info: "Avoid three in a row! Whoever makes one loses." },
        { id: 6,  title: "PYRAMID X-O",   glyph: "/\\",   tone: sun,       b1: "X",    b2: "O",    info: "Pyramid board. Make three in a row to win!" },
        { id: 7,  title: "DIAMOND X-O",   glyph: "<>",    tone: sky,       b1: "X",    b2: "O",    info: "Diamond board. Make a line of 3 and a line of 4!" },
        { id: 8,  title: "5x5 X-O",       glyph: "5x5",   tone: mint,      b1: "X",    b2: "O",    info: "Fill the board. Most lines of three wins!" },
        { id: 9,  title: "4x4 X-O",       glyph: "4x4",   tone: rosePop,   b1: "X",    b2: "O",    info: "Slide your pieces one step. Make three in a row!" },
        { id: 10, title: "WORD X-O",      glyph: "ABC",   tone: sun,       b1: "ABC",  b2: "ABC",  info: "Place letters. Make a real 3-letter word to win!" },
        { id: 11, title: "INFINITY X-O",  glyph: "INF",   tone: lilacPop,  b1: "X",    b2: "O",    info: "Old marks disappear! Make three in a row." }
    ]
}
