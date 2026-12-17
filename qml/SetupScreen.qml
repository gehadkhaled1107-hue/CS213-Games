import QtQuick
import QtQuick.Controls

Item {
    id: root
    property int gameId: 0
    signal startRequested(string name1, int type1, string name2, int type2)
    signal back()

    readonly property var titles: Theme.games.map(function(g) { return g.title })
    readonly property var badge1: Theme.games.map(function(g) { return g.b1 })
    readonly property var badge2: Theme.games.map(function(g) { return g.b2 })
    readonly property bool smart: Game.smartAvailable(gameId)

    // two random girls watch from the sides; a new pair every time this screen opens
    function shuffledNames() {
        var a = ["nora", "mimi", "lulu", "tota"]
        a.sort(function() { return Math.random() - 0.5 })
        return a
    }
    readonly property var girlList: [gl, gr]
    function pickGirls() {
        var n = shuffledNames()
        console.log("setup girls:", n[0], n[1])
        gl.who = n[0]; gr.who = n[1]
        gl.pose = "stand"; gr.pose = "stand"
    }
    Component.onCompleted: pickGirls()
    onVisibleChanged: if (visible) { pickGirls(); gl.say("Good luck!", 2000); rightTalk.restart() }
    Timer { id: rightTalk; interval: 900; onTriggered: gr.say("Have fun!", 2000) }
    Timer {
        interval: 2300; repeat: true; running: root.visible
        onTriggered: {
            var g = root.girlList[Math.floor(Math.random() * 2)]
            var acts = ["cheer", "cheek", "point", "shy", "look", "sitCheek", "sitCalm", "laugh"]
            g.act(acts[Math.floor(Math.random() * acts.length)], 2200)
        }
    }

    Backdrop { anchors.fill: parent }

    PixelButton { x: 28; y: 24; label: "< BACK"; tone: Theme.paper; onClicked: root.back() }

    Text {
        anchors.horizontalCenter: parent.horizontalCenter
        y: 36
        text: root.titles[root.gameId]
        color: Theme.ink
        font.family: Theme.px; font.pixelSize: 24
        Text { z: -1; x: 3; y: 3; text: parent.text; color: Theme.rosePop; font: parent.font }
    }
    Text {
        anchors.horizontalCenter: parent.horizontalCenter
        y: 80
        text: "WHO IS PLAYING?"
        color: Theme.muted
        font.family: Theme.px; font.pixelSize: 8
    }

    // girl height: as big as the free space at the sides allows
    readonly property real mH: Math.max(200, Math.min(root.height * 0.5, ((root.width - 900) / 2 - 24) / 0.38))
    readonly property real boxY: (root.height - 196) / 2

    Girl {
        id: gl
        who: "nora"
        figureHeight: root.mH
        anchors.left: parent.left; anchors.leftMargin: 20
        anchors.bottom: parent.bottom; anchors.bottomMargin: 20
    }
    Girl {
        id: gr
        who: "tota"
        figureHeight: root.mH
        phaseMs: 700
        anchors.right: parent.right; anchors.rightMargin: 20
        anchors.bottom: parent.bottom; anchors.bottomMargin: 20
    }

    // ---------- player 1 ----------
    Item {
        id: col1
        width: 330; height: parent.height - 120
        x: Math.max(24, parent.width * 0.5 - 330 - 110)
        y: root.boxY
        PixelBox {
            id: p1
            width: parent.width; height: 196
            y: 0
            color: Theme.paper
            Column {
                anchors.fill: parent; anchors.margins: 16; spacing: 12
                Row {
                    spacing: 10
                    Text { text: "PLAYER 1"; color: Theme.rose; font.family: Theme.px; font.pixelSize: 16 }
                    Rectangle { width: b1.width + 14; height: 24; color: Theme.rosePop; border.width: 3; border.color: Theme.ink
                        Text { id: b1; anchors.centerIn: parent; text: root.badge1[root.gameId]; font.family: Theme.px; font.pixelSize: 8; color: Theme.ink } }
                }
                TextField {
                    id: n1
                    width: parent.width; height: 40
                    text: "Player 1"; maximumLength: 10; selectByMouse: true
                    font.family: Theme.px; font.pixelSize: 16; color: Theme.ink
                    leftPadding: 10
                    background: Rectangle { color: "white"; border.width: 3; border.color: n1.activeFocus ? Theme.rose : Theme.ink }
                }
                TypePicker { id: t1; smartEnabled: root.smart }
            }
        }
    }

    // ---------- player 2 ----------
    Item {
        id: col2
        width: 330; height: parent.height - 120
        x: Math.min(parent.width - 330 - 24, parent.width * 0.5 + 110)
        y: root.boxY
        PixelBox {
            width: parent.width; height: 196
            y: 0
            Column {
                anchors.fill: parent; anchors.margins: 16; spacing: 12
                Row {
                    spacing: 10
                    Text { text: "PLAYER 2"; color: Theme.lilacDeep; font.family: Theme.px; font.pixelSize: 16 }
                    Rectangle { width: b2.width + 14; height: 24; color: Theme.lilacPop; border.width: 3; border.color: Theme.ink
                        Text { id: b2; anchors.centerIn: parent; text: root.badge2[root.gameId]; font.family: Theme.px; font.pixelSize: 8; color: Theme.ink } }
                }
                TextField {
                    id: n2
                    width: parent.width; height: 40
                    text: "Player 2"; maximumLength: 10; selectByMouse: true
                    font.family: Theme.px; font.pixelSize: 16; color: Theme.ink
                    leftPadding: 10
                    background: Rectangle { color: "white"; border.width: 3; border.color: n2.activeFocus ? Theme.lilacDeep : Theme.ink }
                }
                TypePicker { id: t2; value: 0; smartEnabled: root.smart }
            }
        }
    }

    // ---------- center ----------
    Column {
        anchors.horizontalCenter: parent.horizontalCenter
        y: root.boxY + 8
        spacing: 26
        Text {
            anchors.horizontalCenter: parent.horizontalCenter
            text: "VS"
            color: Theme.ink
            font.family: Theme.px; font.pixelSize: 40
            Text { z: -1; x: 4; y: 4; text: "VS"; color: Theme.sun; font: parent.font }
        }
        PixelButton {
            anchors.horizontalCenter: parent.horizontalCenter
            label: "START!"
            fontSize: 24
            tone: Theme.mint
            onClicked: root.startRequested(n1.text, t1.value, n2.text, t2.value)
        }
    }
}
