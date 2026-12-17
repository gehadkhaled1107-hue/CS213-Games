import QtQuick

// Draws a tiny pixel sprite with nearest-neighbor scaling so pixels stay sharp.
Item {
    id: root

    property url source
    property int pixelScale: 4
    property int idleMs: 1600
    property int idleDelay: 0

    width: sprite.width
    height: sprite.height

    Image {
        id: sprite
        source: root.source
        smooth: false
        mipmap: false
        cache: true
        fillMode: Image.Pad
        width: implicitWidth * root.pixelScale
        height: implicitHeight * root.pixelScale

        SequentialAnimation on y {
            running: sprite.status === Image.Ready
            loops: Animation.Infinite
            PauseAnimation { duration: root.idleDelay }
            NumberAnimation {
                from: 0
                to: -6
                duration: root.idleMs / 2
                easing.type: Easing.InOutSine
            }
            NumberAnimation {
                from: -6
                to: 0
                duration: root.idleMs / 2
                easing.type: Easing.InOutSine
            }
        }
    }
}
