#include <QJsonDocument>
#include <QJsonObject>
#include <QNetworkAccessManager>
#include <QNetworkReply>

// 网络管理
class NetworkManager : public QObject {
    Q_OBJECT
   public:
    NetworkManager(QObject* parent = nullptr);
    // post 请求
    void post(QJsonObject json, QString url);
    // get 请求
    void get(QString url);

   private:
    QNetworkAccessManager* m_manager;

    void sendRequest(QString url,
                     std::function<QNetworkReply*(QNetworkRequest, QJsonObject)> callback,
                     QJsonObject json = QJsonObject());

   signals:
    // 请求完成
    void requested(QString url, QByteArray data, bool success, QString errorString);
};

NetworkManager::NetworkManager(QObject* parent) : QObject(parent) {
    m_manager = new QNetworkAccessManager(this);
}

void NetworkManager::post(QJsonObject json, QString url) {
    auto callback = [=](QNetworkRequest request, QJsonObject json) -> QNetworkReply* {
        return m_manager->post(request, QJsonDocument(json).toJson());
    };
    sendRequest(url, callback, json);
}

void NetworkManager::get(QString url) {
    auto callback = [=](QNetworkRequest request, QJsonObject json) -> QNetworkReply* {
        return m_manager->get(request);
    };
    sendRequest(url, callback);
}

void NetworkManager::sendRequest(
    QString url, std::function<QNetworkReply*(QNetworkRequest, QJsonObject)> callback,
    QJsonObject json) {
    QNetworkRequest request;
    request.setUrl(QUrl(url));
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");

    QNetworkReply* reply = callback(request, json);
    connect(reply, &QNetworkReply::finished, this, [=]() {
        bool success = reply->error() == QNetworkReply::NoError;
        QByteArray data = success ? reply->readAll() : QByteArray();
        QString errorString = success ? "" : reply->errorString();

        emit requested(url, data, success, errorString);
        reply->deleteLater();
    });
}
