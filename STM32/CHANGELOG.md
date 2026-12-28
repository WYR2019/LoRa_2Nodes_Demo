# Changelog

All notable changes to this project will be documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.1.0/),
and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

## [UnReleased]

### Added

### Fixed
- 完善接收执行器信息不准确的bug.

### Changed
- 改进 LoRa 发送函数初始化.

## [0.0.1-beta4]
2026.12.24

### Added
- 基本完善 MQTT 上报 json 字符串.

### Fixed
- 改进 MQTT 上报函数中长度超过256时截断的小bug.
- 改进 MQTT 上报时因 json 字符串过长导致无法全部发送的问题.
- 改进了 LoRa 处理十六进制协议的一些bug.

### Changed

## [0.0.1-beta3]
2026.11.26

### Added
- 新增了环形缓冲区以代替原有的不合理的缓冲区.

### Fixed
- 改善了由于环形缓冲区提取字符串时未去掉 '\0' 字符串导致的 ESP8266 指令解析有误的问题.

### Changed
- 改变了串口发送函数的底层.
- 改变了 ESP8266 发送 AT 指令的底层函数.

## [0.0.1-beta2]
2026.11.18

### Added
- 新增 Environment Node 和 Gateway Node 的温度控制模式.

### Fixed
- 修复一些 bug .

## [0.0.1-beta1]
2026.11.15

### Added
- 完善了 Environment Node 对风扇和加湿器的控制代码.

### Fixed
- 改进了 Environment Node 由于开启空闲中断却没配置导致的，接收 LoRa 网关节点下发的命令后停止发送数据的bug .
- 改进了 Environment Node 接收命令函数中 switch case 表达式错误的问题.