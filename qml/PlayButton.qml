import QtQuick

Rectangle {
    id: root

    signal clicked()

    width: 200
    height: 56
    radius: 10
    color: mouse.pressed ? Theme.rosePressed
         : mouse.containsMouse ? Theme.roseHover
         : Theme.rose

    border.width: 3
    border.color: Theme.pixelBrown

    // Tiny pixel shadow under the pill.
    Rectangle {
        z: -1
        anchors.fill: parent
        anchors.topMargin: 4
        radius: parent.radius
        color: "#783E4E"
        opacity: 0.35
    }

    Text {
        anchors.centerIn: parent
        text: "PLAY"
        color: Theme.cream
        font.family: Theme.textFamily
        font.pixelSize: 16
        font.bold: true
        font.letterSpacing: 3
    }

    MouseArea {
        id: mouse
        anchors.fill: parent
        hoverEnabled: true
        cursorShape: Qt.PointingHandCursor
        onClicked: root.clicked()
    }

    scale: mouse.pressed ? 0.97 : 1.0
    Behavior on scale { NumberAnimation { duration: 90 } }
    Behavior on color { ColorAnimation { duration: 120 } }
}
