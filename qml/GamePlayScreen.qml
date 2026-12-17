import QtQuick

Item {
    id: root
    signal menuRequested()
    signal restartRequested()

    readonly property var titles: Theme.games.map(function(g) { return g.title })
    readonly property var sym1: Theme.games.map(function(g) { return g.b1 })
    readonly property var sym2: Theme.games.map(function(g) { return g.b2 })
    property int selectedNumber: 0
    property string selectedLetter: ""
    readonly property real mH: Math.max(170, Math.min(250, height * 0.3))

    Backdrop { anchors.fill: parent }

    // ---------- top bar ----------
    PixelButton { x: 24; y: 18; label: "MENU"; fontSize: 8; tone: Theme.paper; onClicked: root.menuRequested() }
    PixelButton { anchors.right: parent.right; anchors.rightMargin: 24; y: 18; label: "RESTART"; fontSize: 8; tone: Theme.paper; onClicked: root.restartRequested() }

    Text {
        anchors.horizontalCenter: parent.horizontalCenter
        y: 18
        text: root.titles[Game.gameId] === undefined ? "" : root.titles[Game.gameId]
        color: Theme.ink
        font.family: Theme.px; font.pixelSize: 16
    }

    // whose turn
    Text {
        id: turnText
        anchors.horizontalCenter: parent.horizontalCenter
        y: 52
        font.family: Theme.px; font.pixelSize: 16
        color: Game.gameOver ? Theme.ink : (Game.currentPlayer === 0 ? Theme.rose : Theme.lilacDeep)
        text: Game.gameOver ? (Game.result === 3 ? "IT'S A DRAW" : "GAME OVER")
            : Game.busy ? ((Game.currentPlayer === 0 ? Game.name1 : Game.name2).toUpperCase() + " IS THINKING...")
            : ((Game.currentPlayer === 0 ? Game.name1 : Game.name2).toUpperCase() + "'S TURN"
               + (Game.currentSymbol !== "" ? "  [" + Game.currentSymbol + "]" : ""))
        SequentialAnimation on opacity {
            running: !Game.gameOver
            loops: Animation.Infinite
            NumberAnimation { to: 0.55; duration: 650 }
            NumberAnimation { to: 1.0; duration: 650 }
        }
    }

    // small hint for the games that need more than one click
    Text {
        anchors.horizontalCenter: parent.horizontalCenter
        y: 76
        visible: Game.humanTurn && (Game.gameId === 9 || Game.gameId === 10)
        color: Theme.muted
        font.family: Theme.px; font.pixelSize: 8
        text: Game.gameId === 9 ? (Game.selectedIndex >= 0 ? "NOW CLICK AN EMPTY SQUARE NEXT TO IT" : "CLICK ONE OF YOUR PIECES")
                                : (root.selectedLetter === "" ? "PICK A LETTER, THEN A SQUARE" : "NOW CLICK A SQUARE")
    }

    // ---------- the board ----------
    GameBoard {
        id: board
        anchors.left: parent.left; anchors.right: parent.right
        anchors.leftMargin: 250; anchors.rightMargin: 250
        anchors.top: parent.top; anchors.topMargin: 96
        anchors.bottom: tray.top; anchors.bottomMargin: 18
        selectedNumber: root.selectedNumber
        selectedLetter: root.selectedLetter
        onCellClicked: (i) => {
            if (!Game.humanTurn) return
            if (Game.gameId === 1) {
                if (root.selectedNumber === 0) {
                    root.girlSay("Pick a number!")
                    return
                }
                Game.placeNumber(i, root.selectedNumber)
            } else if (Game.gameId === 10) {
                if (root.selectedLetter === "") {
                    root.girlSay("Pick a letter!")
                    return
                }
                Game.placeLetter(i, root.selectedLetter)
            } else {
                Game.clickCell(i)
            }
        }
    }

    // the bottom area: numbers for Numerical, letters for Word X-O
    Item {
        id: tray
        width: parent.width
        height: Game.gameId === 1 ? 98 : (Game.gameId === 10 ? 118 : 0)
        anchors.bottom: parent.bottom; anchors.bottomMargin: 44
        NumberTray {
            visible: Game.gameId === 1
            width: 9 * 56 + 8 * 10; height: 98
            anchors.horizontalCenter: parent.horizontalCenter
            selected: root.selectedNumber
            onNumberPicked: (n) => root.selectedNumber = n
        }
        LetterTray {
            visible: Game.gameId === 10
            width: 13 * 46; height: 118
            anchors.horizontalCenter: parent.horizontalCenter
            selected: root.selectedLetter
            onLetterPicked: (l) => root.selectedLetter = l
        }
    }

    // ---------- player cards (the girls are NOT players, they only cheer) ----------
    Repeater {
        model: 2
        PixelBox {
            readonly property bool first: index === 0
            x: first ? 24 : root.width - width - 24
            y: 100
            width: 200; height: 70
            color: (!Game.gameOver && Game.currentPlayer === index) ? (first ? Theme.rosePop : Theme.lilacPop) : Theme.paper
            Column {
                anchors.centerIn: parent; spacing: 8
                Text { anchors.horizontalCenter: parent.horizontalCenter; color: Theme.ink; font.family: Theme.px; font.pixelSize: 14
                       text: first ? Game.name1 : Game.name2 }
                Text { anchors.horizontalCenter: parent.horizontalCenter; color: Theme.ink; font.family: Theme.px; font.pixelSize: 8
                       text: Game.gameId === 4 ? ("SCORE " + (first ? Game.score1 : Game.score2))
                             : ((first ? root.sym1[Game.gameId] : root.sym2[Game.gameId]) + ((first ? Game.type1 : Game.type2) === 0 ? "" : " - CPU")) }
            }
        }
    }

    // ---------- the four girls cheer from the sides ----------
    Girl { id: g1; who: "nora"; figureHeight: root.mH; phaseMs: 0
           anchors.left: parent.left; anchors.leftMargin: 10; anchors.bottom: parent.bottom; anchors.bottomMargin: 16 }
    Girl { id: g2; who: "lulu"; figureHeight: root.mH * 0.92; phaseMs: 400
           anchors.left: g1.right; anchors.leftMargin: -14; anchors.bottom: parent.bottom; anchors.bottomMargin: 16 }
    Girl { id: g4; who: "tota"; figureHeight: root.mH; phaseMs: 800
           anchors.right: parent.right; anchors.rightMargin: 10; anchors.bottom: parent.bottom; anchors.bottomMargin: 16 }
    Girl { id: g3; who: "mimi"; figureHeight: root.mH * 0.92; phaseMs: 1200
           anchors.right: g4.left; anchors.rightMargin: -14; anchors.bottom: parent.bottom; anchors.bottomMargin: 16 }

    function shuffledNames() {
        var a = ["nora", "mimi", "lulu", "tota"]
        a.sort(function() { return Math.random() - 0.5 })
        return a
    }
    readonly property var girlList: [g1, g2, g3, g4]
    readonly property var cheerPoses: ["cheer", "cheek", "point", "laugh"]
    function randomGirl() { return girlList[Math.floor(Math.random() * 4)] }
    function girlSay(text) { randomGirl().say(text, 1800) }
    function cheerRandom(kind) {
        var g = randomGirl()
        g.say(Chat.pick(kind), 1800)
        g.act(cheerPoses[Math.floor(Math.random() * cheerPoses.length)], 1800)
    }
    function allCheer() {
        for (var i = 0; i < 4; i++) girlList[i].act(i % 2 === 0 ? "cheer" : "laugh", 4000)
    }

    Connections {
        target: Game
        function onStarted() {
            var names = root.shuffledNames()
            console.log("play girls:", names)
            for (var i = 0; i < 4; i++) root.girlList[i].who = names[i]
            root.selectedNumber = 0
            root.selectedLetter = ""
            overlay.open = false
            g1.say(Chat.pick("start"), 2200); g4.act("cheer", 1600)
        }
        function onMoved(who, byAI) {
            root.selectedNumber = 0
            root.selectedLetter = ""
            if (Game.gameOver) return
            if (Math.random() < 0.55) root.cheerRandom("good")
        }
        function onRejected(who) { var g = root.randomGirl(); g.say(Chat.pick("oops"), 1800); g.act("shy", 1600) }
        function onWasted(who) { var g = root.randomGirl(); g.say(Chat.pick("wasted"), 2000); g.act("shy", 1600) }
        function onFinished(result) { resultTimer.start() }
    }

    Timer {
        id: resultTimer
        interval: 1200
        onTriggered: {
            root.allCheer()
            if (Game.result === 3) { g1.say(Chat.pick("draw"), 4500); g4.say(Chat.pick("draw"), 4500) }
            else { g1.say(Chat.pick("win"), 4500); g3.say(Chat.pick("good"), 4500); g4.say(Chat.pick("lose"), 4500) }
            overlay.open = true
        }
    }

    ResultOverlay {
        id: overlay
        anchors.fill: parent
        z: 50
        onAgain: { open = false; root.restartRequested() }
        onMenu: { open = false; root.menuRequested() }
    }
}
