import QtQuick

// A square "pixel" panel: thick ink border + hard offset shadow (no rounded corners).
Item {
    id: root
    property color color: Theme.paper
    property color borderColor: Theme.ink
    property int borderWidth: 4
    property int shadow: 6
    property color shadowColor: Theme.ink
    default property alias content: body.data

    Rectangle {
        x: root.shadow; y: root.shadow
        width: root.width; height: root.height
        color: root.shadowColor
        antialiasing: false
    }
    Rectangle {
        id: body
        anchors.fill: parent
        color: root.color
        border.width: root.borderWidth
        border.color: root.borderColor
        antialiasing: false
    }
}
