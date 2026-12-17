import QtQuick

// Soft floating pixel hearts, stars, and sparkles.
Item {
    id: root
    clip: true

    Repeater {
        model: 14

        Image {
            id: mote
            source: {
                const kind = index % 3
                if (kind === 0)
                    return "qrc:/sprites/heart.png"
                if (kind === 1)
                    return "qrc:/sprites/star.png"
                return "qrc:/sprites/sparkle.png"
            }
            smooth: false
            mipmap: false
            width: implicitWidth * (index % 2 === 0 ? 3 : 2)
            height: implicitHeight * (index % 2 === 0 ? 3 : 2)
            opacity: 0.2
            x: 24 + (index * 89) % Math.max(48, root.width - 40)
            y: 28 + (index * 53) % Math.max(48, root.height - 40)

            SequentialAnimation on y {
                loops: Animation.Infinite
                NumberAnimation {
                    duration: 2200 + index * 90
                    easing.type: Easing.InOutSine
                    from: mote.y
                    to: mote.y - 16
                }
                NumberAnimation {
                    duration: 2200 + index * 90
                    easing.type: Easing.InOutSine
                    to: mote.y
                }
            }

            SequentialAnimation on opacity {
                loops: Animation.Infinite
                NumberAnimation { to: 0.55; duration: 900 + index * 40 }
                NumberAnimation { to: 0.12; duration: 900 + index * 40 }
            }
        }
    }
}
