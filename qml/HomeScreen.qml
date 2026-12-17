import QtQuick

Item {
    id: root
    signal playRequested()

    Backdrop { anchors.fill: parent }

    readonly property real girlH: Math.min(root.height * 0.44, 360)
    readonly property real titleSize: Math.max(32, Math.min(96, Math.floor(root.width * 0.78 / 11 / 8) * 8))

    // ---------- big title in the middle ----------
    Column {
        id: titleBlock
        anchors.horizontalCenter: parent.horizontalCenter
        y: Math.max(24, root.height * 0.07)
        spacing: 16

        Text {
            anchors.horizontalCenter: parent.horizontalCenter
            text: "WELCOME TO"
            color: Theme.lilacDeep
            font.family: Theme.px; font.pixelSize: 16
        }
        Item {
            width: titleText.width + 8; height: titleText.height + 8
            anchors.horizontalCenter: parent.horizontalCenter
            Text { x: 8; y: 8; text: "BOARD GAMES"; color: Theme.rosePop
                   font.family: Theme.px; font.pixelSize: root.titleSize }
            Text { id: titleText; x: 0; y: 0; text: "BOARD GAMES"; color: Theme.ink
                   font.family: Theme.px; font.pixelSize: root.titleSize }
        }
        Text {
            anchors.horizontalCenter: parent.horizontalCenter
            text: Theme.games.length + " CLASSIC GAMES"
            color: Theme.pixelBrown
            font.family: Theme.px; font.pixelSize: 10
        }
        Item { width: 1; height: 4 }
        PixelButton {
            anchors.horizontalCenter: parent.horizontalCenter
            label: "PLAY"
            fontSize: 24
            tone: Theme.rosePop
            onClicked: root.playRequested()
        }
    }

    // ---------- the four girls, side by side under the title ----------
    Row {
        id: girls
        anchors.horizontalCenter: parent.horizontalCenter
        anchors.bottom: parent.bottom
        anchors.bottomMargin: root.height * 0.035
        spacing: 18
        Girl { id: g1; who: "nora"; figureHeight: root.girlH; phaseMs: 0;   offsetX: 0 }
        Girl { id: g2; who: "lulu"; figureHeight: root.girlH; phaseMs: 300; offsetX: 0 }
        Girl { id: g3; who: "mimi"; figureHeight: root.girlH; phaseMs: 600; offsetX: 0 }
        Girl { id: g4; who: "tota"; figureHeight: root.girlH; phaseMs: 900; offsetX: 0 }
    }

    // new random order + walk in from both sides, every time the home screen shows
    function shuffledNames() {
        var a = ["nora", "mimi", "lulu", "tota"]
        a.sort(function() { return Math.random() - 0.5 })
        return a
    }
    function enter() {
        var names = shuffledNames()
        console.log("home girls:", names)
        var list = [g1, g2, g3, g4]
        var from = [-500, -500, 500, 500]
        for (var i = 0; i < 4; i++) { list[i].who = names[i]; list[i].pose = "walk"; list[i].offsetX = from[i] }
        walkIn.restart()
        safety.restart()
    }
    Component.onCompleted: enter()
    onVisibleChanged: if (visible) enter()
    // safety: whatever happens, the girls end up standing in the middle
    Timer { id: safety; interval: 3500
        onTriggered: { var l = [g1, g2, g3, g4]; for (var i = 0; i < 4; i++) { l[i].offsetX = 0; l[i].pose = "stand" } } }
    ParallelAnimation {
        id: walkIn
        NumberAnimation { target: g1; property: "offsetX"; to: 0; duration: 2000; easing.type: Easing.OutCubic }
        NumberAnimation { target: g2; property: "offsetX"; to: 0; duration: 2300; easing.type: Easing.OutCubic }
        NumberAnimation { target: g3; property: "offsetX"; to: 0; duration: 2300; easing.type: Easing.OutCubic }
        NumberAnimation { target: g4; property: "offsetX"; to: 0; duration: 2000; easing.type: Easing.OutCubic }
        onFinished: {
            g1.pose = "stand"; g2.pose = "stand"; g3.pose = "stand"; g4.pose = "stand"
            g1.say("Hi hi!", 1800); hello.start()
        }
    }
    Timer { id: hello; interval: 700; onTriggered: { g3.say("Let's play!", 1800); g2.act("cheer", 1500) } }

    // every couple of seconds one girl does something: cheer, sit, lean, point...
    readonly property var acts: ["cheer", "cheek", "point", "shy", "look", "sitCheek", "sitCalm", "laugh", "lying"]
    readonly property var girlList: [g1, g2, g3, g4]
    Timer {
        interval: 2300; repeat: true; running: root.visible
        onTriggered: {
            if (walkIn.running) return
            var g = root.girlList[Math.floor(Math.random() * 4)]
            var r = Math.random()
            if (r < 0.2) {                       // lean toward the middle (like leaning on the title)
                g.lean = (g === g1 || g === g2) ? 7 : -7
                g.act("look", 2200)
                leanBack.target = g; leanBack.restart()
            } else {
                g.act(root.acts[Math.floor(Math.random() * root.acts.length)], 2200)
            }
            if (Math.random() < 0.4) g.say(Chat.pick("greet"), 1800)
        }
    }
    Timer { id: leanBack; property var target: null; interval: 2200; onTriggered: if (target) target.lean = 0 }
}
