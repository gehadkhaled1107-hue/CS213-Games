import QtQuick
import QtQuick.Controls

ApplicationWindow {
    id: window
    visible: true
    width: 1280
    height: 820
    minimumWidth: 1024
    minimumHeight: 700
    title: "Board Games"
    color: Theme.roomTop

    // 0 home, 1 choose game, 2 players, 3 playing
    property int page: 0
    property int pickedGame: 0

    HomeScreen {
        anchors.fill: parent
        visible: opacity > 0.01
        opacity: window.page === 0 ? 1 : 0
        Behavior on opacity { NumberAnimation { duration: 220 } }
        onPlayRequested: window.page = 1
    }
    GameSelectScreen {
        anchors.fill: parent
        visible: opacity > 0.01
        opacity: window.page === 1 ? 1 : 0
        Behavior on opacity { NumberAnimation { duration: 220 } }
        onPicked: (id) => { window.pickedGame = id; window.page = 2 }
        onBack: window.page = 0
    }
    SetupScreen {
        anchors.fill: parent
        gameId: window.pickedGame
        visible: opacity > 0.01
        opacity: window.page === 2 ? 1 : 0
        Behavior on opacity { NumberAnimation { duration: 220 } }
        onBack: window.page = 1
        onStartRequested: (n1, t1, n2, t2) => {
            Game.startGame(window.pickedGame, n1, t1, n2, t2)
            window.page = 3
        }
    }
    GamePlayScreen {
        anchors.fill: parent
        visible: opacity > 0.01
        opacity: window.page === 3 ? 1 : 0
        Behavior on opacity { NumberAnimation { duration: 220 } }
        onMenuRequested: { Game.leave(); window.page = 1 }
        onRestartRequested: Game.restart()
    }
}
