pragma Singleton
import QtQuick

// Short friendly lines the girls can say. pick("kind") returns a random one.
QtObject {
    readonly property var lines: ({
        greet:   ["Hi hi! Play!", "Hello!", "Let's play!", "Pick a game!"],
        start:   ["Good luck!", "Have fun!", "Let's go!", "You can do it!"],
        good:    ["Good job!", "Nice move!", "Great one!", "Wow, clever!", "Well done!"],
        oops:    ["Oops! Not there", "Try another!", "Not allowed!"],
        wasted:  ["Oh no! It's used", "Careful!"],
        win:     ["Congrats!", "Well played!", "Hooray!", "Champion!"],
        lose:    ["Good game!", "So close!", "Nice try!"],
        draw:    ["A tie! Wow", "Well played!"],
        poke:    ["Hehe! Tickles", "Boop!", "Hi hi!", "Wheee!", "Hey!"]
    })

    // the four girls in random order (so different girls show up every time)
    function shuffled() {
        var a = ["nora", "mimi", "lulu", "tota"]
        for (var i = a.length - 1; i > 0; i--) {
            var j = Math.floor(Math.random() * (i + 1))
            var t = a[i]; a[i] = a[j]; a[j] = t
        }
        return a
    }

    function pick(kind) {
        var a = lines[kind]
        return a[Math.floor(Math.random() * a.length)]
    }
}
