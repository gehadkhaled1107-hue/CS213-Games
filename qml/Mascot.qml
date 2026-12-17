import QtQuick

// One of the 3D-style girls. She breathes, turns a little (fake 3D), hops, and talks in a pixel bubble.
// mood: "idle" | "active" (it is her turn) | "happy" (won) | "sad" (lost)
Item {
    id: root

    property url source
    property real figureHeight: 320
    property real aspect: 0.55        // image width / height (braids 0.546, clapping 0.487)
    property string mood: "idle"
    property string bubbleText: ""
    property int bubbleMs: 2600
    property real phaseMs: 0          // makes the two girls move out of sync

    // animated values
    property real breathe: 1.0
    property real yaw: 0
    property real spin: 0
    property real hop: 0
    property real wiggle: 0
    property real sadLean: mood === "sad" ? 6 : 0
    Behavior on sadLean { NumberAnimation { duration: 500; easing.type: Easing.OutCubic } }

    width: Math.round(figureHeight * aspect)
    height: figureHeight

    function say(text, ms) {
        bubbleText = text
        bubbleMs = ms === undefined ? 2600 : ms
        bubble.shown = true
        hideTimer.restart()
    }
    function poke() {
        say(Chat.pick("poke"), 1800)
        pokeAnim.restart()
    }

    Timer { id: hideTimer; interval: root.bubbleMs; onTriggered: bubble.shown = false }

    // soft contact shadow on the floor
    Rectangle {
        anchors.horizontalCenter: parent.horizontalCenter
        y: root.height - 8
        width: root.width * 0.8 * (1.0 - root.hop / (root.figureHeight * 0.9))
        height: 16
        radius: 8
        color: Theme.ink
        opacity: 0.18
    }

    Item {
        id: body
        width: root.width
        height: root.height
        y: -root.hop
        transformOrigin: Item.Bottom
        scale: root.breathe
        rotation: root.wiggle + root.sadLean
        // rotating around the vertical axis gives a little "3D turntable" feel
        transform: Rotation {
            origin.x: body.width / 2
            origin.y: body.height / 2
            axis { x: 0; y: 1; z: 0 }
            angle: root.yaw + root.spin
        }

        Image {
            id: img
            anchors.fill: parent
            source: root.source
            fillMode: Image.PreserveAspectFit
            smooth: true
            mipmap: true
            sourceSize.height: Math.round(root.figureHeight * 2)
        }
        MouseArea {
            anchors.fill: parent
            cursorShape: Qt.PointingHandCursor
            onClicked: root.poke()
        }
    }

    // ---- always-on idle motion ----
    SequentialAnimation {
        running: true; loops: Animation.Infinite
        PauseAnimation { duration: root.phaseMs }
        NumberAnimation { target: root; property: "breathe"; from: 1.0; to: 1.024; duration: 1500; easing.type: Easing.InOutSine }
        NumberAnimation { target: root; property: "breathe"; from: 1.024; to: 1.0; duration: 1500; easing.type: Easing.InOutSine }
    }
    SequentialAnimation {
        running: true; loops: Animation.Infinite
        PauseAnimation { duration: root.phaseMs }
        NumberAnimation { target: root; property: "yaw"; from: -8; to: 8; duration: 2600; easing.type: Easing.InOutSine }
        NumberAnimation { target: root; property: "yaw"; from: 8; to: -8; duration: 2600; easing.type: Easing.InOutSine }
    }

    // ---- mood motion ----
    SequentialAnimation {   // her turn: small impatient hops
        running: root.mood === "active"; loops: Animation.Infinite; alwaysRunToEnd: true
        NumberAnimation { target: root; property: "hop"; to: root.figureHeight * 0.035; duration: 380; easing.type: Easing.OutQuad }
        NumberAnimation { target: root; property: "hop"; to: 0; duration: 380; easing.type: Easing.InQuad }
        PauseAnimation { duration: 500 }
    }
    ParallelAnimation {     // winner: big happy jumps + wiggle
        running: root.mood === "happy"; loops: Animation.Infinite; alwaysRunToEnd: true
        SequentialAnimation {
            NumberAnimation { target: root; property: "hop"; to: root.figureHeight * 0.11; duration: 280; easing.type: Easing.OutQuad }
            NumberAnimation { target: root; property: "hop"; to: 0; duration: 280; easing.type: Easing.InQuad }
        }
        SequentialAnimation {
            NumberAnimation { target: root; property: "wiggle"; to: 4; duration: 280 }
            NumberAnimation { target: root; property: "wiggle"; to: -4; duration: 280 }
        }
    }
    onMoodChanged: if (mood !== "happy") wiggle = 0

    SequentialAnimation {   // click: hop + full 3D spin
        id: pokeAnim
        ParallelAnimation {
            NumberAnimation { target: root; property: "spin"; from: 0; to: 360; duration: 700; easing.type: Easing.InOutQuad }
            SequentialAnimation {
                NumberAnimation { target: root; property: "hop"; to: root.figureHeight * 0.08; duration: 350; easing.type: Easing.OutQuad }
                NumberAnimation { target: root; property: "hop"; to: 0; duration: 350; easing.type: Easing.InQuad }
            }
        }
        PropertyAction { target: root; property: "spin"; value: 0 }
    }

    // ---- speech bubble (pixel style) ----
    TextMetrics { id: tm; font.family: Theme.px; font.pixelSize: 16; text: root.bubbleText }

    Item {
        id: bubble
        property bool shown: false
        width: label.width + 32
        height: label.implicitHeight + 28
        anchors.horizontalCenter: parent.horizontalCenter
        y: -height - 14 - root.hop
        z: 20
        opacity: shown ? 1 : 0
        scale: shown ? 1 : 0.5
        visible: opacity > 0.01
        transformOrigin: Item.Bottom
        Behavior on opacity { NumberAnimation { duration: 160 } }
        Behavior on scale { NumberAnimation { duration: 260; easing.type: Easing.OutBack } }

        Rectangle {   // little tail
            width: 14; height: 14
            rotation: 45
            x: bubble.width / 2 - 7
            y: bubble.height - 9
            color: Theme.paper
            border.width: 4; border.color: Theme.ink
            antialiasing: false
        }
        PixelBox {
            anchors.fill: parent
            shadow: 4
            Text {
                id: label
                anchors.centerIn: parent
                width: Math.min(236, tm.width)
                text: root.bubbleText
                color: Theme.ink
                wrapMode: Text.WordWrap
                horizontalAlignment: Text.AlignHCenter
                lineHeight: 1.25
                font.family: Theme.px
                font.pixelSize: 16
            }
        }
    }
}
