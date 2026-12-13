# QtIM‑RemoteFileManager

## 中文

基于 C++11 + Qt5.14 实现的 C/S 架构即时通讯与远程文件管理系统。 使用自定义二进制 PDU 协议处理 TCP 粘包、分包问题。 支持点对点聊天、离线消息同步。 通过线程池实现分片文件上传下载。 对接 MySQL 完成账号认证与好友关系管理。

技术栈：C++11、Qt5.14、TCP Socket、自定义二进制 PDU 协议、MySQL、QThreadPool

功能特性： 自定义协议，处理 TCP 粘包、半包 点对点私聊，离线消息存储同步 多线程分片文件上传、下载 MySQL 用户登录注册，好友管理

本项目为独立开发的客户端服务端项目，用于简历展示。

------

## English

This is a C/S architecture instant messaging and remote file management system implemented with C++11 and Qt 5.14. A custom binary PDU protocol is used to handle TCP sticky packets and half‑packets. Supports peer‑to‑peer chat and offline message synchronization. Thread pool is adopted to realize chunked file upload and download. Integrates MySQL for account authentication and friend relationship management.

Tech Stack: C++11, Qt5.14, TCP Socket, Custom Binary PDU Protocol, MySQL, QThreadPool

Features: Custom protocol resolves TCP sticky and half packets Peer‑to‑peer chat and offline message storage synchronization Multi‑thread chunked file upload and download MySQL user register, login and friend management

This is an independently developed client‑server project for resume demonstration.