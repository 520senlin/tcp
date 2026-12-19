#pragma once

#include "logger.h"
#include "tcp.h"

namespace tcp {
class Client {
  public:
    static Client *Instance() {
        static Client instance;
        return &instance;
    }

    void Init(const std::string &host) {
        srand(static_cast<unsigned int>(time(nullptr)));

        auto pos = host.find(":");
        if (pos == std::string::npos) {
            LOGE("host format error");
            return;
        }
        ip_ = host.substr(0, pos);
        port_ = static_cast<uint32_t>(std::stoi(host.substr(pos + 1)));
    }

    void Start(const std::string &path) {
        // 1、创建 tcp_socket
        int lfd = socket(AF_INET, SOCK_STREAM, 0);
        if (lfd < 0) {
            LOGE("socket error");
            return;
        }

        // 2、设置服务端地址
        sockaddr_in addr{};
        addr.sin_family = AF_INET;
        addr.sin_port = htons(port_);
        if (inet_pton(AF_INET, ip_.c_str(), &addr.sin_addr) != 1) {
            LOGE("inet_pton error");
            close(lfd);
            return;
        }

        // 3、连接服务器
        int ret = connect(lfd, reinterpret_cast<sockaddr *>(&addr), sizeof(addr));
        if (ret < 0) {
            LOGE("connect error");
            close(lfd);
            return;
        }

        LOGI("连接服务器成功");

        // 4、读取文件
        if (!ReadFile(path)) {
            close(lfd);
            return;
        }

        LOGI("文件读取成功，大小: " + std::to_string(content_.size()));

        // 5、发送文件
        if (!SendFile(lfd)) {
            close(lfd);
            return;
        }

        LOGI("文件发送完成");

        close(lfd);
    }

  private:
    Client() = default;
    virtual ~Client() = default;
    Client(const Client &) = delete;
    Client &operator=(const Client &) = delete;

    // 读取指定文件
    bool ReadFile(const std::string &path) {
        std::ifstream file(path, std::ios::binary);
        if (!file.is_open()) {
            LOGE("打开文件: {} 失败", path);
            return false;
        }

        std::ostringstream ss;
        ss << file.rdbuf();
        if (file.bad()) {
            LOGE("读取文件: {} 失败", path);
            return false;
        }
        content_ = ss.str();

        return true;
    }

    // 发送指定长度的数据
    bool SendData(int fd, const char *data, size_t size) {
        size_t total = 0;

        while (total < size) {

            // 随机生成 1~999 字节
            size_t send_len = rand() % 99 + 1;

            // 不超过剩余数据长度
            send_len = std::min(send_len, size - total);

            ssize_t len = send(fd, data + total, send_len, 0);

            if (len > 0) {
                total += static_cast<size_t>(len);
            } else if (len < 0 && errno == EINTR) {
                continue;
            } else {
                LOGE("send error");
                return false;
            }
        }

        return true;
    }

    // 发送文件长度 + 文件内容
    bool SendFile(int fd) {

        // 1、构造协议头
        MessageHeader header{};
        header.send_seq = ++send_seq_;
        header.recv_seq = recv_seq_;
        header.data_size = content_.size();

        // 2、转换网络字节序
        uint64_t send_seq = HostToNetwork64(header.send_seq);
        uint64_t recv_seq = HostToNetwork64(header.recv_seq);
        uint64_t data_size = HostToNetwork64(header.data_size);

        // 3、发送发送序号
        if (!SendData(fd, reinterpret_cast<const char *>(&send_seq), sizeof(send_seq))) {
            return false;
        }

        // 4、发送接收序号
        if (!SendData(fd, reinterpret_cast<const char *>(&recv_seq), sizeof(recv_seq))) {
            return false;
        }

        // 5、发送数据长度
        if (!SendData(fd, reinterpret_cast<const char *>(&data_size), sizeof(data_size))) {
            return false;
        }

        // 6、发送实际内容
        if (!SendData(fd, content_.data(), content_.size())) {
            return false;
        }

        return true;
    }

    // uint64_t 主机字节序转网络字节序
    static uint64_t HostToNetwork64(uint64_t value) {
        uint32_t high = htonl(static_cast<uint32_t>(value >> 32));
        uint32_t low = htonl(static_cast<uint32_t>(value));

        return (static_cast<uint64_t>(low) << 32) | high;
    }

  private:
    std::string ip_ = "127.0.0.1";
    uint32_t port_ = 8080;

    std::string content_;
    uint64_t send_seq_ = 0;
    uint64_t recv_seq_ = 0;
};

} // namespace tcp