import QtQuick

// One of the four girls. She is only a cheerful helper: she waves, cheers and says short messages.
// pose = which picture to show (stand, cheer, cheek, point, shy, look, walk, sitCheek, sitCalm, laugh, lying ...)
Item {
    id: root
    property string who: "nora"
    property string pose: "stand"
    property real figureHeight: 300
    property int phaseMs: 0
    property real offsetX: 0      // used for walking in
    property real lean: 0         // degrees, leaning to one side
    property string idlePose: "stand"
    Behavior on lean { NumberAnimation { duration: 400; easing.type: Easing.InOutSine } }

    readonly property string base: "qrc:/girls/" + who + "_"
    Image { id: ref; source: root.base + "stand.png"; visible: false }
    readonly property real k: ref.implicitHeight > 0 ? figureHeight / ref.implicitHeight : 1
    width: ref.implicitWidth * k
    height: figureHeight

    property real breath: 1.0
    property real hop: 0

    function say(text, ms) {
        bubbleText.text = text
        bubble.shown = true
        hideTimer.interval = ms === undefined ? 2200 : ms
        hideTimer.restart()
    }
    function act(p, ms) {          // show a pose for a while, then go back
        root.pose = p
        backTimer.interval = ms === undefined ? 1800 : ms
        backTimer.restart()
    }

    onPoseChanged: if (pose !== idlePose) hopAnim.restart()

    Timer { id: backTimer; onTriggered: root.pose = root.idlePose }
    Timer { id: hideTimer; onTriggered: bubble.shown = false }

    SequentialAnimation on breath {
        loops: Animation.Infinite
        PauseAnimation { duration: root.phaseMs }
        NumberAnimation { to: 1.025; duration: 900; easing.type: Easing.InOutSine }
        NumberAnimation { to: 1.0; duration: 900; easing.type: Easing.InOutSine }
    }
    SequentialAnimation {
        id: hopAnim
        NumberAnimation { target: root; property: "hop"; to: 16; duration: 130; easing.type: Easing.OutQuad }
        NumberAnimation { target: root; property: "hop"; to: 0; duration: 180; easing.type: Easing.InQuad }
    }

    Item {
        id: body
        anchors.fill: parent
        transform: [
            Scale { origin.x: root.width / 2; origin.y: root.height; yScale: root.breath },
            Rotation { origin.x: root.width / 2; origin.y: root.height; angle: root.lean },
            Translate { x: root.offsetX; y: -root.hop }
        ]
        Behavior on opacity { NumberAnimation { duration: 150 } }

        Image {
            id: img
            source: root.base + root.pose + ".png"
            width: implicitWidth * root.k
            height: implicitHeight * root.k
            smooth: true
            anchors.horizontalCenter: parent.horizontalCenter
            y: root.height - height
        }

        // speech bubble
        Rectangle {
            id: bubble
            property bool shown: false
            visible: opacity > 0.01
            opacity: shown ? 1 : 0
            Behavior on opacity { NumberAnimation { duration: 180 } }
            anchors.horizontalCenter: parent.horizontalCenter
            y: img.y - height - 6
            width: bubbleText.width + 28
            height: bubbleText.height + 22
            color: Theme.paper
            border.color: Theme.ink
            border.width: 3
            Text {
                id: bubbleText
                anchors.centerIn: parent
                color: Theme.ink
                font.family: Theme.px
                font.pixelSize: 10
            }
            Rectangle {   // little tail
                width: 10; height: 10; color: Theme.paper
                border.color: Theme.ink; border.width: 3
                rotation: 45
                anchors.horizontalCenter: parent.horizontalCenter
                y: parent.height - 6
                z: -1
            }
        }
    }

    MouseArea {   // poke her!
        anchors.fill: parent
        onClicked: { root.act("cheer", 1200); root.say(Chat.pick("poke"), 1500) }
    }
}
