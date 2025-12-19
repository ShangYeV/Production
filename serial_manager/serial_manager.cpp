#include <QMutex>
#include <QQueue>
#include <QSerialPort>
#include <QTimer>

#include "config/config.h"

// 串口管理
class SerialManager : public QObject {
    Q_OBJECT
   public:
    SerialManager(QObject* parent = nullptr);
    ~SerialManager();
    bool isOpen() const { return m_serial->isOpen(); };
    void setPortName(const QString& portName) { m_serial->setPortName(portName); };

    bool open();
    void close();
    void write(const QByteArray& bytes);
    QByteArray readAll();

   private:
    QTimer* m_timeoutTimer;  // 超时计时器，根据实际情况使用
    QSerialPort* m_serial;
    QByteArray m_buffer;
    QQueue<QByteArray> m_sendPool;
    QMutex m_poolMutex;

    void initialize();
    void setupSerial();
    void setupTimer();

   private slots:
    void receiveRead();
    void processSendPool();
    void onTimeout();

   signals:
    // 已读取到数据
    void readyRead();
    // 超时
    void timeout();
};

SerialManager::SerialManager(QObject* parent) : QObject(parent) { initialize(); }

SerialManager::~SerialManager() { close(); }

bool SerialManager::open() {
    if (!m_serial->open(QIODevice::ReadWrite)) {
        WARNING << m_serial->portName() << "打开失败: " << m_serial->errorString();
        return false;
    }

    m_buffer.clear();

    {
        QMutexLocker locker(&m_poolMutex);
        m_sendPool.clear();
    }

    return true;
}

void SerialManager::close() {
    if (m_timeoutTimer->isActive()) m_timeoutTimer->stop();
    if (m_serial->isOpen()) {
        m_serial->clear();
        m_serial->close();
    }
};

void SerialManager::write(const QByteArray& bytes) {
    if (!m_serial->isOpen()) {
        WARNING << m_serial->portName() << "未打开。";
        return;
    }
    {
        QMutexLocker locker(&m_poolMutex);
        m_sendPool.enqueue(bytes);
        // DEBUG << m_serial->portName() << "添加到发送池: " << bytes.toHex(' ').toUpper();
    }
}

QByteArray SerialManager::readAll() {
    QByteArray bytes = m_buffer;
    m_buffer.clear();
    return bytes;
}

void SerialManager::initialize() {
    setupSerial();
    setupTimer();
}

void SerialManager::setupSerial() {
    // 串口配置 根据实际情况修改
    m_serial = new QSerialPort(this);
    m_serial->setBaudRate(QSerialPort::Baud115200);
    m_serial->setDataBits(QSerialPort::Data8);
    m_serial->setParity(QSerialPort::NoParity);
    m_serial->setStopBits(QSerialPort::OneStop);
    m_serial->setFlowControl(QSerialPort::NoFlowControl);
    m_serial->setReadBufferSize(32768);

    connect(m_serial, &QSerialPort::readyRead, this, &SerialManager::receiveRead);
}

void SerialManager::setupTimer() {
    m_timeoutTimer = new QTimer(this);
    m_timeoutTimer->setSingleShot(true);
    m_timeoutTimer->setInterval(10000);  // 时间根据实际情况修改
    connect(m_timeoutTimer, &QTimer::timeout, this, &SerialManager::onTimeout);
}

void SerialManager::receiveRead() {
    QByteArray bytes;
    while (m_serial->bytesAvailable()) {
        bytes.append(m_serial->readAll());
    }
    DEBUG << m_serial->portName() << "收: " << bytes.toHex(' ').toUpper();
    m_buffer.append(bytes);
    emit readyRead();
}

void SerialManager::processSendPool() {
    QMutexLocker locker(&m_poolMutex);

    if (m_sendPool.isEmpty()) return;

    QByteArray data = m_sendPool.dequeue();
    DEBUG << m_serial->portName() << "发: " << data.toHex(' ').toUpper();
    m_serial->write(data);
}

void SerialManager::onTimeout() { emit timeout(); }
