#ifndef DEBUG_H
#define DEBUG_H

#include <QDateTime>
#include <QDebug>
#include <QFile>
#include <QSettings>

// 重构日志打印
#define DEBUG qDebug().noquote()
#define WARNING qWarning().noquote()
#define CRITICAL qCritical().noquote()
// 可以使用 qSetMessagePattern 重构日志信息
// qSetMessagePattern(style);
#define STYLE \
    "[%{time yyyy-MM-dd hh:mm:ss.zzz}][%{type}] %{file}:%{line} - %{function} - %{message}"

// 将日志输出至文件，记得使用 qInstallMessageHandler 重定向日志输出位置
// qInstallMessageHandler(logHandler);
void logHandler(QtMsgType type, const QMessageLogContext& context, const QString& msg) {
    QString filePath;
    filePath = "./log/log_" + QDateTime::currentDateTime().toString("yyyy_MM_dd") + ".log";

    QFile file(filePath);
    if (file.open(QIODevice::Append)) {
        QString typeStr;
        switch (type) {
            case QtDebugMsg:
                typeStr = "Debug";
                break;
            case QtInfoMsg:
                typeStr = "Info";
                break;
            case QtWarningMsg:
                typeStr = "Warning";
                break;
            case QtCriticalMsg:
                typeStr = "Critical";
                break;
            case QtFatalMsg:
                typeStr = "Fatal";
                break;
        }

        QString timestamp = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss.zzz");
        QString logMessage = QString("[%1][%2] %3:%4 - %5 - %6")
                                 .arg(timestamp)
                                 .arg(typeStr)
                                 .arg(context.file)
                                 .arg(context.line)
                                 .arg(context.function)
                                 .arg(msg);

        QTextStream stream(&file);
        stream << logMessage << "\n";
    }
}

// INI 文件配置
class ConfigurationInformation : public QObject {
    Q_OBJECT
   public:
    static ConfigurationInformation& interface() {
        static ConfigurationInformation _interface;
        return _interface;
    }
    int getInt(const QString& key, int defaultValue = 0) {
        return m_settings.value(key, defaultValue).toInt();
    }
    float getFloat(const QString& key, float defaultValue = 0.0) {
        return m_settings.value(key, defaultValue).toFloat();
    }
    QString getString(const QString& key, const QString& defaultValue = "") {
        return m_settings.value(key, defaultValue).toString();
    }

    void setValue(const QString& key, const QVariant& value) { m_settings.setValue(key, value); }

   private:
    QSettings m_settings;

    // ./config.ini 可根据实际情况进行修改
    ConfigurationInformation() : m_settings("./config.ini", QSettings::IniFormat) {
        m_settings.setIniCodec("UTF-8");
    }
};

// ConfigurationInformation 类方法化

inline int getConfigInt(const QString& key) {
    return ConfigurationInformation::interface().getInt(key);
}

inline float getConfigFloat(const QString& key) {
    return ConfigurationInformation::interface().getFloat(key);
}

inline QString getConfigString(const QString& key) {
    return ConfigurationInformation::interface().getString(key);
}

inline void setConfigValue(const QString& key, const QVariant& value) {
    ConfigurationInformation::interface().setValue(key, value);
}

#endif  // DEBUG_H
