cmake_minimum_required(VERSION 3.21)

project(BoardGames LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

# Widgets stays linked so the previous kit is not removed.
find_package(Qt6 REQUIRED COMPONENTS Widgets Quick Qml QuickControls2)

# 8-bit font: downloaded once at configure time if it is missing.
set(FONT_FILE "${CMAKE_SOURCE_DIR}/resources/fonts/PressStart2P-Regular.ttf")
if(NOT EXISTS "${FONT_FILE}")
    file(DOWNLOAD
        "https://raw.githubusercontent.com/google/fonts/main/ofl/pressstart2p/PressStart2P-Regular.ttf"
        "${FONT_FILE}" TLS_VERIFY ON)
endif()

qt_standard_project_setup(REQUIRES 6.5)

# The GUI program = QML screens + GameBridge + the ORIGINAL game classes.
# The game .cpp files are only COMPILED here, they are NOT modified.
# (main.cpp and XO-Windows.cpp stay out: they belong to the console build.)
qt_add_executable(BoardGames
    WIN32
    ui/main_qml.cpp
    ui/GameBridge.cpp
    ui/GameBridge.h
    XO_Game.cpp
    Numerical.cpp
    Memory.cpp
    Four_in_a_row.cpp
    SUS.cpp
    Misere_Game.cpp
    pyramid_TicTacToe.cpp
    Diamond_TicTacToe.cpp
    XO_5x5_Tic_Tac_Toe.cpp
    4-4_TicTacToe.cpp
    Word_Tic_Tac_Toe.cpp
    Infinity_Tic_Tac_Toe.cpp
    resources/games.qrc
)

target_include_directories(BoardGames PRIVATE ${CMAKE_SOURCE_DIR})

# Word X-O reads its word list (dic.txt) from the folder of the program.
add_custom_command(TARGET BoardGames POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different ${CMAKE_SOURCE_DIR}/dic.txt $<TARGET_FILE_DIR:BoardGames>)

# Singletons = shared objects every QML file can use by name (Theme.xxx, Chat.xxx)
set_source_files_properties(qml/Theme.qml PROPERTIES QT_QML_SINGLETON_TYPE TRUE)
set_source_files_properties(qml/Chat.qml PROPERTIES QT_QML_SINGLETON_TYPE TRUE)

qt_add_qml_module(BoardGames
    URI BoardGames
    VERSION 1.0
    QML_FILES
        qml/Main.qml
        qml/Theme.qml
        qml/Chat.qml
        qml/Backdrop.qml
        qml/SparkleField.qml
        qml/PixelBox.qml
        qml/PixelButton.qml
        qml/Mascot.qml
        qml/Girl.qml
        qml/HomeScreen.qml
        qml/GameSelectScreen.qml
        qml/GameCard.qml
        qml/SetupScreen.qml
        qml/TypePicker.qml
        qml/GamePlayScreen.qml
        qml/GameBoard.qml
        qml/BoardCell.qml
        qml/NumberTray.qml
        qml/LetterTray.qml
        qml/ResultOverlay.qml
        qml/PixelSprite.qml
        qml/PlayButton.qml
)

target_link_libraries(BoardGames PRIVATE
    Qt6::Widgets
    Qt6::Quick
    Qt6::Qml
    Qt6::QuickControls2
)
