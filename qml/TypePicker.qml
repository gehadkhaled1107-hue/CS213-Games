import QtQuick

// Three chips: HUMAN / RANDOM / SMART. value: 0, 1, 2
Row {
    id: root
    property int value: 0
    property bool smartEnabled: true
    spacing: 8

    Repeater {
        model: ["HUMAN", "RANDOM", "SMART"]
        PixelButton {
            label: modelData
            fontSize: 8
            selected: root.value === index
            enabled: index !== 2 || root.smartEnabled
            tone: Theme.paper
            onClicked: root.value = index
        }
    }
}
