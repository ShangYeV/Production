# 生产专用源码模块库

此库主要存放工业生产所需软件的所需的模块库。
包含 `QT`、`C`、`Python`、`Java` 等语言的模块库。

`QT` 使用版本如下：
>QT 版本 (qmake) 5.9.4
>编译器 MinGW (g++) 5.3.0 32bit

`Python` 版本 >= 3.11.9

***

## 模块库列表

### config

```config.h```
> 用于自定义日志;
> 配置或获取 INI 文件；

### network_manager

pro 文件 (QT) 添加 network 模块

```network_manager.cpp```
> 网络管理模块，进行 post 和 get 请求；

### serial_manager

pro 文件 (QT) 添加 serialport 模块

```serial_manager.cpp```
> 串口管理模块，进行串口读写；

### state_machine

```state_machine_util.cpp```
> 状态机模块，进行状态机控制；

### bluetooth

```connect_ble.py```
> 触发蓝牙连接

### printer

```printer.py```
> BarTender 条码打印；
