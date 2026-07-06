import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Window 2.15

ApplicationWindow {
    visible: true
    width: 400
    height: 300
    title: "OrionLauncher Login"

    property var controller: null

    Column {
        anchors.centerIn: parent
        spacing: 10

        TextField {
            id: usernameField
            placeholderText: "Username"
        }
        TextField {
            id: passwordField
            placeholderText: "Password"
            echoMode: TextInput.Password
        }
        Button {
            text: "Login"
            onClicked: {
                if (controller) {
                    controller.onLoginRequested(usernameField.text, passwordField.text);
                }
            }
        }
        Button {
            text: "Logout"
            onClicked: {
                if (controller) {
                    controller.onLogoutRequested();
                }
            }
        }
        Label {
            id: statusLabel
            text: ""
        }
    }

    Component.onCompleted: {
        // Example: assume C++ context property 'loginController' is set
        controller = loginController;

        if (controller) {
            controller.loginSucceeded.connect(function(username) {
                statusLabel.text = "Logged in as " + username;
            });
            controller.loginFailed.connect(function(error) {
                statusLabel.text = "Login failed: " + error;
            });
            controller.logoutCompleted.connect(function() {
                statusLabel.text = "Logged out";
            });
            controller.operationError.connect(function(error) {
                statusLabel.text = "Error: " + error;
            });
        }
    }
}
