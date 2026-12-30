#include "accountmapper.h"
#include <openssl/crypto.h>
#include <openssl/evp.h>

/*
本项目使用了PBKDF2-HMAC-SHA256的加盐密码验证
每个账户的密码以两种形式被保存在数据库中：盐值 + 哈希结果
输入有4个参数：原始密码、随机盐值、迭代次数、输出长度
由于每个账号都可能有不同的盐值，即使相同的密码最后获得的哈希结果也可能会不同
这个过程是一个不可逆算法。
即使得到了盐值和对应的哈希，也不能反推得到密码本身，破解者只能通过离线暴力破解 / 字典攻击来进行密码破解
*/
constexpr int kIterations = 600000;// 迭代次数
// 把十六进制字符转换成对于的数值
static int hexCharToInt(char c) {
    // A : 10 ...... F : 15
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    return -1;
}

// 把一段十六进制字符串精确解码为指定长度的原始字节数组
static bool fromHex(const std::string& text, unsigned char* data, std::size_t size){
    // 十六进制字符串，长度必须恰好为 2*size; 输出缓冲区; 期望解码出的字节数

    if(size > 0 && data ==nullptr) return false;
    if(text.size() != size * 2) return false;

    for(std::size_t i = 0; i<size; i++){
        int high = hexCharToInt(text[i * 2]);   // 高4位的十六进制字符
        int low = hexCharToInt(text[i * 2 + 1]);// 低4位的十六进制字符

        if(high < 0 || low < 0) return false;

        data[i] = static_cast<unsigned char>(high * 16 + low);  // 一字节8位，对应一个十六进制数
    }

    return true;
}

// 检验密码
static bool checkPassword(const std::string& password,const std::string& saltText,const std::string& hashText){
    unsigned char salt[16]; // 数据库盐
    unsigned char saved[32]; // 数据库的密码哈希
    unsigned char calculated[32]; //本次计算出的密码哈希

    // 把字符串转换成十六进制字节保存到数组里
    if(!fromHex(saltText, salt, sizeof(salt))) return false;
    if(!fromHex(hashText, saved, sizeof(saved))) return false;

    // OpenSSL的PBKDF2实现接口
    int result = PKCS5_PBKDF2_HMAC(
        password.data(), static_cast<int>(password.size()),
        salt, sizeof(salt), kIterations, EVP_sha256(), sizeof(calculated), calculated);
    // 用户密码，密码长度，盐，盐的长度，迭代次数，使用EVP_sha256的标识，输出长度，保存输出结果

    if(result != 1) return false;

    // 比较两个哈希密码
    return CRYPTO_memcmp(calculated, saved, sizeof(saved)) == 0;
}




AccountMapper::AccountMapper(sqlite::Database connection) :
    m_accountConnection(connection)
{
}

// 验证账号密码
bool AccountMapper::authenticate(const std::string& login, const std::string& password, Account& account)const{
    account = {};

    // 账号密码不能为空
    if(login.empty() || password.empty()) return false;

    sqlite::Statement stmt = nullptr;

    // 使用账号或者手机号查询用户
    const char* sql =
        "SELECT id, phone, nickname, salt, password_hash "
        "FROM accounts "
        "WHERE phone = ?1 OR CAST(id AS TEXT) = ?1";

    if(!sqlite::prepare(stmt, m_accountConnection, sql)){
        return false;
    }

    if(!sqlite::bindText(stmt, 1, login) || !sqlite::step(stmt)){
        sqlite3_finalize(stmt);
        return false;
    }

    Account user;

    // 读取用户信息
    user.id = sqlite::columnText(stmt, 0);
    user.phone = sqlite::columnText(stmt, 1);
    user.nickname = sqlite::columnText(stmt, 2);

    std::string salt = sqlite::columnText(stmt, 3);
    std::string hash = sqlite::columnText(stmt, 4);

    // 避免输入同时匹配两个不同的用户
    bool unique = sqlite3_step(stmt) == SQLITE_DONE;

    sqlite3_finalize(stmt);

    // 校验密码
    if(!unique || !checkPassword(password, salt, hash)){
        return false;
    }
    account = user;
    return true;
}