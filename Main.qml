import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15
import QtQuick.Window 2.15

ApplicationWindow {
    id: window
    visible: true
    width: 400
    height: 600
    title: qsTr("Weather App")
    color: "transparent"

    StackView {
        id: stackView
        anchors.fill: parent
        initialItem: authPage
    }
    Component {
        id: authPage

        Item {
            id: root
            anchors.fill: parent
            property bool isLoginMode: true

            Rectangle {
                anchors.centerIn: parent
                width: Math.min(parent.width * 0.9, 420)
                height: 350
                radius: 12
                color: "#f9f9f9"
                border.color: "#ccc"
                border.width: 1

                ColumnLayout {
                    anchors.fill: parent
                    anchors.margins: 20
                    spacing: 16

                    // Кнопки переключения режимов
                    RowLayout {
                        Layout.alignment: Qt.AlignHCenter
                        spacing: 10

                        Button {
                            text: "Авторизация"
                            checkable: true
                            checked: root.isLoginMode
                            onClicked: root.isLoginMode = true
                        }

                        Button {
                            text: "Регистрация"
                            checkable: true
                            checked: !root.isLoginMode
                            onClicked: root.isLoginMode = false
                        }
                    }

                    // Контейнер сдвигающихся форм
                    Item {
                        id: formContainer
                        Layout.fillWidth: true
                        height: Math.max(loginForm.implicitHeight, regForm.implicitHeight)
                        clip: true

                        Row {
                            id: formRow
                            width: formContainer.width * 2
                            height: formContainer.height
                            x: root.isLoginMode ? 0 : -formContainer.width
                            spacing: 0

                            Behavior on x {
                                NumberAnimation { duration: 300; easing.type: Easing.InOutQuad }
                            }

                            // Форма входа
                            Column {
                                id: loginForm
                                width: formContainer.width
                                spacing: 8

                                TextField {
                                    id: loginField
                                    placeholderText: "Логин"
                                    Layout.fillWidth: true
                                }

                                TextField {
                                    id: passwordField
                                    placeholderText: "Пароль"
                                    echoMode: TextInput.Password
                                    Layout.fillWidth: true
                                }

                                Button {
                                    text: "Войти"
                                    Layout.alignment: Qt.AlignHCenter
                                    onClicked: {
                                        errorText.text = ""
                                        weatherClient.authenticate(loginField.text, passwordField.text)
                                    }
                                }
                            }

                            // Форма регистрации
                            Column {
                                id: regForm
                                width: formContainer.width
                                spacing: 8

                                TextField {
                                    id: regLogin
                                    placeholderText: "Новый логин"
                                    Layout.fillWidth: true
                                }

                                TextField {
                                    id: regPass
                                    placeholderText: "Пароль"
                                    echoMode: TextInput.Password
                                    Layout.fillWidth: true
                                }

                                TextField {
                                    id: regRepeat
                                    placeholderText: "Повторите пароль"
                                    echoMode: TextInput.Password
                                    Layout.fillWidth: true
                                }

                                Button {
                                    text: "Зарегистрироваться"
                                    Layout.alignment: Qt.AlignHCenter
                                    onClicked: {
                                        if (regPass.text !== regRepeat.text) {
                                            errorText.text = "Пароли не совпадают"
                                            return
                                        }
                                        errorText.text = ""
                                        weatherClient.registerUser(regLogin.text, regPass.text)
                                    }
                                }
                            }
                        }
                    }

                    // Ошибка с анимацией x
                    Text {
                        id: errorText
                        color: "red"
                        wrapMode: Text.Wrap
                        horizontalAlignment: Text.AlignHCenter
                        Layout.fillWidth: true
                        x: root.isLoginMode ? -20 : 20

                        Behavior on x {
                            NumberAnimation { duration: 300; easing.type: Easing.InOutQuad }
                        }
                    }
                }
            }

            // Сигналы от клиента
            Connections {
                target: weatherClient

                function onAuthenticationResult(success, message) {
                    if (success) {
                        errorText.text = ""
                        stackView.push(cityPage)
                    } else {
                        errorText.text = message
                    }
                }

                function onRegistrationResult(success, message) {
                    if (success) {
                        errorText.text = "Регистрация успешна. Теперь войдите."
                        root.isLoginMode = true
                    } else {
                        errorText.text = message
                    }
                }

                function onErrorOccurred(message) {
                    if (stackView.currentItem === authPage && !isExpectedDisconnect(message))
                        errorText.text = message
                }
            }
        }
    }


    Component {
        id: cityPage

        Item {
            ColumnLayout {
                anchors.fill: parent
                anchors.margins: 20
                spacing: 10
                Layout.alignment: Qt.AlignHCenter

                Button {
                    text: "Назад"
                    visible: stackView.depth > 1
                    onClicked: stackView.pop()
                }

                TextField {
                    id: cityField
                    placeholderText: "Город"
                }

                Button {
                    text: "Получить погоду"
                    onClicked: {
                        errorCityText.text = "";
                        weatherClient.getWeather(cityField.text);
                    }
                }

                Text {
                    id: errorCityText
                    color: "red"
                    horizontalAlignment: Text.AlignHCenter
                    width: parent.width
                }
            }

            Connections {
                target: weatherClient

                function onWeatherDataReceived(city, temperature, description, humidity, feelsLike) {
                    weatherDisplay.city = city;
                    weatherDisplay.temperature = temperature;
                    weatherDisplay.description = description;
                    weatherDisplay.humidity = humidity;
                    weatherDisplay.feelsLike = feelsLike;
                    errorCityText.text = "";
                    stackView.push(weatherPage);
                }
            }
        }
    }
    Component {
        id: weatherPage

        Item {
            ColumnLayout {
                anchors.fill: parent
                anchors.margins: 20
                spacing: 10
                Layout.alignment: Qt.AlignHCenter

                Button {
                    text: "Назад"
                    visible: stackView.depth > 1
                    onClicked: stackView.pop()
                }

                Text { text: "Город: " + weatherDisplay.city }
                Text { text: "Температура: " + weatherDisplay.temperature }
                Text { text: "Ощущается как: " + weatherDisplay.feelsLike }
                Text { text: "Влажность: " + weatherDisplay.humidity }
                Text { text: "Описание: " + weatherDisplay.description }
            }
        }
    }

    QtObject {
        id: weatherDisplay
        property string city: ""
        property string temperature: ""
        property string feelsLike: ""
        property string humidity: ""
        property string description: ""
    }

}
