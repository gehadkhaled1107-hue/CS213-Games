import QtQuick

Item {
    id: root
    signal picked(int id)
    signal back()

    function shuffledNames() {
        var a = ["nora", "mimi", "lulu", "tota"]
        a.sort(function() { return Math.random() - 0.5 })
        return a
    }
    function pickGirls() { var s = shuffledNames(); console.log("select girls:", s[0], s[1]); gl.who = s[0]; gr.who = s[1] }
    Component.onCompleted: pickGirls()
    onVisibleChanged: if (visible) pickGirls()

    Backdrop { anchors.fill: parent }

    PixelButton {
        x: 28; y: 24
        label: "< BACK"
        fontSize: 16
        tone: Theme.paper
        onClicked: root.back()
    }

    Text {
        id: head
        anchors.horizontalCenter: parent.horizontalCenter
        y: 38
        text: "CHOOSE A GAME"
        color: Theme.ink
        font.family: Theme.px; font.pixelSize: 32
        Text { z: -1; x: 4; y: 4; text: parent.text; color: Theme.rosePop; font: parent.font }
    }

    // 12 games in a grid of 4 columns (the data lives in Theme.games)
    readonly property real cardW: Math.min(270, Math.floor((root.width - 200 - 60) / 4))

    Grid {
        anchors.horizontalCenter: parent.horizontalCenter
        y: 110
        columns: 4
        spacing: 20
        Repeater {
            model: Theme.games
            GameCard {
                width: root.cardW; height: 170
                gameId: modelData.id
                title: modelData.title
                info: modelData.info
                glyph: modelData.glyph
                tone: modelData.tone
                onPicked: (id) => root.picked(id)
            }
        }
    }

    // the girls peek in from the corners
    Girl {
        id: gl
        who: "nora"
        figureHeight: Math.min(190, root.height * 0.24)
        anchors.left: parent.left; anchors.leftMargin: 14
        anchors.bottom: parent.bottom; anchors.bottomMargin: 10
    }
    Girl {
        id: gr
        who: "tota"
        figureHeight: Math.min(190, root.height * 0.24)
        anchors.right: parent.right; anchors.rightMargin: 14
        anchors.bottom: parent.bottom; anchors.bottomMargin: 10
        phaseMs: 700
    }
}
