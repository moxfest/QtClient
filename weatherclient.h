#ifndef WEATHERCLIENT_H
#define WEATHERCLIENT_H

#include <QObject>
#include <QTcpSocket>
#include <QQmlEngine>
#include <QString>

class WeatherClient : public QObject
{
    Q_OBJECT


    Q_PROPERTY(bool isConnecting READ isConnecting NOTIFY connectingChanged)
    Q_PROPERTY(QString connectionStatus READ connectionStatus NOTIFY connectionStatusChanged)

public:
    explicit WeatherClient(QObject *parent = nullptr);

    bool isConnecting() const { return m_isConnecting; }
    QString connectionStatus() const { return m_connectionStatus; }

    Q_INVOKABLE void authenticate(const QString &login, const QString &password);
    Q_INVOKABLE void getWeather(const QString &city);
    Q_INVOKABLE void registerUser(const QString &login, const QString &password);


signals:
    void authenticationResult(bool success, const QString &message);
    void weatherDataReceived(const QString &city, const QString &temperature, const QString &description, const QString &humidity, const QString &feelsLike);
    void errorOccurred(const QString &error);
    void connectingChanged();
    void connectionStatusChanged();
    void registrationResult(bool success, const QString &message);


private slots:
    void onConnected();
    void onDataReceived();
    void onDisconnected();
    void onSocketError();

private:

    void connectToServer();
    void setConnecting(bool connecting);
    void setConnectionStatus(const QString &status);
void parseWeatherData(const QString &data);
    QTcpSocket *m_socket;
    QString m_pendingRequest;
    bool m_isConnecting;
    QString m_connectionStatus;
    bool m_expectedDisconnect = false;
};

#endif // WEATHERCLIENT_H
