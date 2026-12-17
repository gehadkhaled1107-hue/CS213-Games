import QtQuick

// Calm pixel garden: sky, trees, flowers, bench, lamps and a brick path.
Item {
    Rectangle { anchors.fill: parent; color: "#FBE9CF" }
    Image {
        anchors.fill: parent
        source: "qrc:/sprites/garden.png"
        fillMode: Image.PreserveAspectCrop
        verticalAlignment: Image.AlignBottom
        smooth: false
    }
}
