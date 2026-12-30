#pragma once
#include <string>
#include <unordered_map>
#include <chrono>

// 每个手机号只保留最近一次申请的验证码
class VerificationService{
public:
    // 为手机号生成验证码并设置有效期，返回新验证码
    std::string issue(const std::string& phone);

    // 检查验证码是否匹配且未过期，校验时不删除验证码
    bool verify(const std::string& phone, const std::string& code) const;

    // 使该手机号的验证码失效
    void invalidate(const std::string& phone);

private:
    // 保存验证码和过期时间
    struct Code {
        std::string value;
        std::chrono::steady_clock::time_point expires;
    };

    std::unordered_map<std::string, Code> m_codes;
};
