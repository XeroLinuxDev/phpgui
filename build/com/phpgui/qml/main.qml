import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import QtQuick.Dialogs

import com.phpgui

ApplicationWindow {
    id: root
    width: 760
    height: 610
    minimumWidth: 620
    minimumHeight: 520
    visible: true
    title: "PhpGUI — Local PHP Server"

    // Transparent so KWin blur shows through
    color: "transparent"

    background: Rectangle {
        color: Qt.rgba(palette.window.r, palette.window.g, palette.window.b, 0.82)
    }

    // ── Backend ─────────────────────────────────────────────────────────────
    ServerManager { id: server }

    // ── Folder dialogs ───────────────────────────────────────────────────────
    FolderDialog {
        id: existingDialog
        title: "Select existing project folder"
        onAccepted: {
            var p = selectedFolder.toString()
            if (p.startsWith("file://")) p = p.slice(7)
            existingPathField.text = p
            server.projectPath = p
        }
    }

    FolderDialog {
        id: newParentDialog
        title: "Select parent folder for new project"
        onAccepted: {
            var p = selectedFolder.toString()
            if (p.startsWith("file://")) p = p.slice(7)
            var name = newNameField.text.trim()
            newPathField.text = name.length > 0 ? p + "/" + name : p
        }
    }

    // ── Root layout ──────────────────────────────────────────────────────────
    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 20
        spacing: 14

        // ── Header ──────────────────────────────────────────────────────────
        RowLayout {
            Layout.fillWidth: true
            spacing: 12

            // Logo
            Image {
                source: "qrc:/com/phpgui/assets/logo.png"
                sourceSize.width: 42
                sourceSize.height: 42
                Layout.preferredWidth: 42
                Layout.preferredHeight: 42
                fillMode: Image.PreserveAspectFit
                smooth: true
            }

            ColumnLayout {
                spacing: 2
                Label {
                    text: "PHP Server Manager"
                    font.pixelSize: 20
                    font.bold: true
                }
                Label {
                    text: "Test your PHP Project locally with ease."
                    font.pixelSize: 11
                    font.italic: true
                    opacity: 0.6
                }
            }

            Item { Layout.fillWidth: true }

            // Status dot (blinks while running)
            Rectangle {
                width: 12; height: 12; radius: 6
                color: server.running ? "#2ecc71" : "#e74c3c"
                SequentialAnimation on opacity {
                    running: server.running
                    loops: Animation.Infinite
                    NumberAnimation { to: 0.2; duration: 700; easing.type: Easing.InOutSine }
                    NumberAnimation { to: 1.0; duration: 700; easing.type: Easing.InOutSine }
                }
            }

            Label {
                text: server.status
                font.pixelSize: 13
                color: server.running ? "#2ecc71" : palette.windowText
            }
        }

        Rectangle { height: 1; color: palette.mid; Layout.fillWidth: true }

        // ── Two-up cards ─────────────────────────────────────────────────────
        RowLayout {
            Layout.fillWidth: true
            spacing: 14

            // New Project card
            Rectangle {
                Layout.fillWidth: true
                height: 175
                color: Qt.rgba(palette.base.r, palette.base.g, palette.base.b, 0.6)
                radius: 8
                border.color: palette.mid
                border.width: 1

                ColumnLayout {
                    anchors.fill: parent
                    anchors.margins: 14
                    spacing: 10

                    Label { text: "New Project"; font.pixelSize: 14; font.bold: true }

                    RowLayout {
                        spacing: 6; Layout.fillWidth: true
                        Label { text: "Name:"; font.pixelSize: 12; opacity: 0.7 }
                        TextField {
                            id: newNameField
                            placeholderText: "optional subfolder name"
                            Layout.fillWidth: true
                            font.pixelSize: 12
                            background: Rectangle {
                                color: Qt.rgba(palette.base.r, palette.base.g, palette.base.b, 0.7)
                                border.color: palette.mid
                                radius: 4
                            }
                        }
                    }

                    RowLayout {
                        spacing: 6; Layout.fillWidth: true
                        TextField {
                            id: newPathField
                            placeholderText: "/home/user/projects/myapp"
                            Layout.fillWidth: true
                            font.pixelSize: 12
                            background: Rectangle {
                                color: Qt.rgba(palette.base.r, palette.base.g, palette.base.b, 0.7)
                                border.color: palette.mid
                                radius: 4
                            }
                        }
                        Button {
                            text: "Browse…"; font.pixelSize: 12
                            onClicked: newParentDialog.open()
                        }
                    }

                    Button {
                        text: "Create Folder & Start Server"
                        Layout.fillWidth: true
                        highlighted: true
                        enabled: newPathField.text.trim() !== "" && !server.running
                        font.pixelSize: 12
                        onClicked: server.createAndStart(newPathField.text.trim())
                    }
                }
            }

            // Existing Project card
            Rectangle {
                Layout.fillWidth: true
                height: 175
                color: Qt.rgba(palette.base.r, palette.base.g, palette.base.b, 0.6)
                radius: 8
                border.color: palette.mid
                border.width: 1

                ColumnLayout {
                    anchors.fill: parent
                    anchors.margins: 14
                    spacing: 10

                    Label { text: "Existing Project"; font.pixelSize: 14; font.bold: true }

                    // Spacer matching the "Name:" row height so Start Server lines up
                    // with "Create Folder & Start Server" across both cards
                    Item { Layout.preferredHeight: newNameField.height }

                    RowLayout {
                        spacing: 6; Layout.fillWidth: true
                        TextField {
                            id: existingPathField
                            placeholderText: "Select or type project folder…"
                            Layout.fillWidth: true
                            font.pixelSize: 12
                            text: server.projectPath
                            onTextChanged: server.projectPath = text
                            background: Rectangle {
                                color: Qt.rgba(palette.base.r, palette.base.g, palette.base.b, 0.7)
                                border.color: palette.mid
                                radius: 4
                            }
                        }
                        Button {
                            text: "Browse…"; font.pixelSize: 12
                            onClicked: existingDialog.open()
                        }
                    }

                    Button {
                        text: "Start Server"
                        Layout.fillWidth: true
                        highlighted: true
                        enabled: existingPathField.text.trim() !== "" && !server.running
                        font.pixelSize: 12
                        onClicked: {
                            server.projectPath = existingPathField.text.trim()
                            server.startServer()
                        }
                    }
                }
            }
        }

        // ── Controls row ─────────────────────────────────────────────────────
        RowLayout {
            Layout.fillWidth: true
            spacing: 10

            Button {
                text: "Stop Server"
                enabled: server.running
                onClicked: server.stopServer()
            }

            Button {
                text: "Clear Log"
                onClicked: server.clearLog()
            }

            Item { Layout.fillWidth: true }

            Label {
                visible: server.running
                text: "http://localhost:" + server.port
                color: "#3daee9"
                font.underline: true
                font.pixelSize: 13
                MouseArea {
                    anchors.fill: parent
                    cursorShape: Qt.PointingHandCursor
                    onClicked: Qt.openUrlExternally("http://localhost:" + server.port)
                }
            }
        }

        // ── Log output ───────────────────────────────────────────────────────
        Rectangle {
            Layout.fillWidth: true
            Layout.fillHeight: true
            color: Qt.rgba(0.1, 0.11, 0.17, 0.75)
            radius: 6
            border.color: palette.mid
            border.width: 1

            ScrollView {
                id: logScroll
                anchors.fill: parent
                anchors.margins: 8
                clip: true

                TextArea {
                    id: logArea
                    text: server.log
                    readOnly: true
                    wrapMode: TextArea.WrapAnywhere
                    font.family: "monospace"
                    font.pixelSize: 12
                    color: "#cdd6f4"
                    background: null
                    selectByMouse: true

                    onTextChanged: {
                        logScroll.ScrollBar.vertical.position =
                            1.0 - logScroll.ScrollBar.vertical.size
                    }
                }
            }
        }
    }
}
