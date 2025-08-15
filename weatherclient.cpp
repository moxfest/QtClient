#include "weatherclient.h"
#include <QDebug>
#include <QRegularExpression>

WeatherClient::WeatherClient(QObject *parent)
    : QObject(parent)
    , m_socket(new QTcpSocket(this))
    , m_isConnecting(false)
    , m_connectionStatus("Не подключен")
{
    connect(m_socket, &QTcpSocket::connected, this, &WeatherClient::onConnected);
    connect(m_socket, &QTcpSocket::readyRead, this, &WeatherClient::onDataReceived);
    connect(m_socket, &QTcpSocket::disconnected, this, &WeatherClient::onDisconnected);
    connect(m_socket, QOverload<QAbstractSocket::SocketError>::of(&QAbstractSocket::errorOccurred),
            this, &WeatherClient::onSocketError);
}

void WeatherClient::authenticate(const QString &login, const QString &password)
{
    m_pendingRequest = QString("AUTH:%1:%2").arg(login, password);
    m_expectedDisconnect = true;
    connectToServer();
}
void WeatherClient::registerUser(const QString &login, const QString &password)
{
    m_pendingRequest = QString("REGISTER:%1:%2").arg(login, password);
    m_expectedDisconnect = true;
    connectToServer();
}
void WeatherClient::getWeather(const QString &city)
{
    m_pendingRequest = QString("WEATHER:%1").arg(city);
    connectToServer();
}

void WeatherClient::connectToServer()
{
    if (m_socket->state() == QAbstractSocket::ConnectedState ||
        m_socket->state() == QAbstractSocket::ConnectingState) {
        m_socket->abort(); // Мгновенно обрывает текущую попытку или соединение
    }

    setConnecting(true);
    setConnectionStatus("Подключение к серверу...");
qDebug() << "connectToServer() called. Socket state:" << m_socket->state();
    m_socket->connectToHost("127.0.0.1", 8585);
    qDebug() << "connectToServer() called. Socket state:" << m_socket->state();
}

void WeatherClient::onConnected()
{
    setConnectionStatus("Отправка запроса...");

    qDebug() << "Подключено к серверу, отправляем:" << m_pendingRequest;

    m_socket->write(m_pendingRequest.toUtf8());
    m_socket->flush(); // Подстраховка
}
void WeatherClient::onDataReceived()
{
    QByteArray data = m_socket->readAll();
    QString response = QString::fromUtf8(data).trimmed();

    qDebug() << "Получен ответ:" << response;

    setConnecting(false);
    setConnectionStatus("Обработка ответа...");

    if (m_pendingRequest.startsWith("AUTH:")) {
        // Обработка ответа авторизации
        if (response.startsWith("SUCCESS:")) {
            emit authenticationResult(true, "Авторизация успешна");
        } else {
            emit authenticationResult(false, "Неверный логин или пароль");
        }
    } else if (m_pendingRequest.startsWith("WEATHER:")) {
        // Обработка ответа с погодой
        if (response.startsWith("WEATHER_DATA:")) {
            parseWeatherData(response);
        } else if (response.startsWith("ERROR:")) {
            emit errorOccurred(response.mid(6).trimmed());
        }
    }
    else if (m_pendingRequest.startsWith("REGISTER:")) {
        // Обработка ответа регистрации
        if (response.startsWith("SUCCESS:")) {
            emit registrationResult(true, "Регистрация успешна");
        } else {
            emit registrationResult(false, response.mid(6).trimmed()); // предполагаем, что ошибка приходит как "ERROR: сообщение"
        }
    }
}
void WeatherClient::parseWeatherData(const QString &data)
{
    QStringList lines = data.split('\n');

    QString city, temperature, feelsLike, humidity, description;

    for (const QString &line : lines) {
        QString cleanLine = line.trimmed();

        if (cleanLine.startsWith("Город: ")) {
            city = cleanLine.mid(QString("Город: ").length()).trimmed();
        } else if (cleanLine.startsWith("Температура: ")) {
            temperature = cleanLine.mid(QString("Температура: ").length()).trimmed();
        } else if (cleanLine.startsWith("Ощущается как: ")) {
            feelsLike = cleanLine.mid(QString("Ощущается как: ").length()).trimmed();
        } else if (cleanLine.startsWith("Влажность: ")) {
            humidity = cleanLine.mid(QString("Влажность: ").length()).trimmed();
        } else if (cleanLine.startsWith("Описание: ")) {
            description = cleanLine.mid(QString("Описание: ").length()).trimmed();
        }
    }

    emit weatherDataReceived(city, temperature, description, humidity, feelsLike);
}

void WeatherClient::onDisconnected()
{
    m_expectedDisconnect = false;
    setConnecting(false);
    setConnectionStatus("Отключен от сервера");
    qDebug() << "Отключено от сервера";
}

void WeatherClient::onSocketError()
{
    if (m_expectedDisconnect) {
        // Сброс флага, чтобы он не остался висеть
        m_expectedDisconnect = false;
        return;  // Игнорируем ошибку при ожидаемом отключении
    }

    setConnecting(false);
    setConnectionStatus("Ошибка подключения");

    QString errorString = m_socket->errorString();
    qDebug() << "Ошибка сокета:" << errorString;
    emit errorOccurred("Ошибка подключения: " + errorString);
}
void WeatherClient::setConnecting(bool connecting)
{
    if (m_isConnecting != connecting) {
        m_isConnecting = connecting;
        emit connectingChanged();
    }
}

void WeatherClient::setConnectionStatus(const QString &status)
{
    if (m_connectionStatus != status) {
        m_connectionStatus = status;
        emit connectionStatusChanged();
    }
}
