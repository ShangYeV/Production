#include <QCoreApplication>
#include <QFinalState>
#include <QStateMachine>

#include "config/config.h"

// 自定义状态机
// 特殊情况需手动销毁
class StateMachineBuilder : public QObject {
    Q_OBJECT
   public:
    StateMachineBuilder(QObject* parent = nullptr);
    ~StateMachineBuilder();

    // 添加状态
    StateMachineBuilder& addState(const QString& name, std::function<void()> action);

    template <typename T>
    StateMachineBuilder& addState(const QString& name, T* sender, void (T::*method)());

    // 添加转换
    template <typename T, typename Signal>
    StateMachineBuilder& addTransition(const QString& from, const QString& to, T* sender,
                                       Signal signal);
    template <typename T, typename Signal>
    StateMachineBuilder& addTransition(const QString& from, T* sender, Signal signal);
    template <typename T, typename Signal>

    // 设置终态状态机的连接
    StateMachineBuilder& connectToFinal(T* sender, Signal signal);

    // 设置初始状态
    void setInitialState(const QString& name);
    void start();

   private:
    QStateMachine* m_machine;
    QMap<QString, QState*> m_states;
    QFinalState* m_finalState;
};

template <typename T>
StateMachineBuilder& StateMachineBuilder::addState(const QString& name, T* sender,
                                                   void (T::*method)()) {
    if (!m_states.contains(name)) {
        m_states[name] = new QState(m_machine);
    }

    std::function<void()> wrappedAction = std::bind(method, sender);
    connect(m_states[name], &QState::entered, this, [=]() {
        if (wrappedAction) wrappedAction();
    });
    return *this;
}

template <typename T, typename Signal>
StateMachineBuilder& StateMachineBuilder::addTransition(const QString& from, const QString& to,
                                                        T* sender, Signal signal) {
    if (!m_states.contains(from) || !m_states.contains(to)) {
        WARNING << "无效状态名称：" << from << " -> " << to;
    } else {
        m_states[from]->addTransition(sender, signal, m_states[to]);
    }
    return *this;
}

template <typename T, typename Signal>
StateMachineBuilder& StateMachineBuilder::addTransition(const QString& from, T* sender,
                                                        Signal signal) {
    if (!m_states.contains(from)) {
        WARNING << "无效状态名称：" << from << " -> 最终";
    } else {
        m_states[from]->addTransition(sender, signal, m_finalState);
    }
    return *this;
}

template <typename T, typename Signal>
StateMachineBuilder& StateMachineBuilder::connectToFinal(T* sender, Signal signal) {
    for (auto name : m_states.keys()) {
        m_states[name]->addTransition(sender, signal, m_finalState);
    }
}

StateMachineBuilder::StateMachineBuilder(QObject* parent)
    : QObject(parent),
      m_machine(new QStateMachine(this)),
      m_finalState(new QFinalState(m_machine)) {
    connect(m_finalState, &QFinalState::entered, this, [=]() {
        // DEBUG << "状态机已结束";
    });
}

StateMachineBuilder::~StateMachineBuilder() {
    if (m_machine->isRunning()) m_machine->stop();
    // DEBUG << m_states.keys()[0] << "状态机已销毁";
}

void StateMachineBuilder::setInitialState(const QString& name) {
    if (!m_states.contains(name)) {
        WARNING << "无效状态名称：" << name;
        return;
    }
    m_machine->setInitialState(m_states[name]);
}

StateMachineBuilder& StateMachineBuilder::addState(const QString& name,
                                                   std::function<void()> action) {
    if (!m_states.contains(name)) {
        m_states[name] = new QState(m_machine);
    }

    connect(m_states[name], &QState::entered, this, [=]() {
        if (action) action();
    });
    return *this;
}

void StateMachineBuilder::start() {
    connect(m_machine, &QStateMachine::finished, this, &QObject::deleteLater);
    m_machine->start();
}
