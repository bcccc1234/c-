#pragma once

#include <functional>
#include <list>
#include <string>
#include <unordered_map>

#include "Command.hpp"
#include "PoseHandler.hpp"

namespace adas
{
    // 用别名简化超长类型，提高可读性
    using Cmder = std::function<void(PoseHandler &poseHandler)>;
    using CmderList = std::list<Cmder>;

    // 指令工厂：把“字符 -> 命令”的映射收拢到 command 层，全程序只建一份
    class CmderFactory final
    {
    public:
        CmderFactory() noexcept = default;
        ~CmderFactory() noexcept = default;

        CmderFactory(const CmderFactory &) = delete;
        CmderFactory &operator=(const CmderFactory &) = delete;

        // 传入指令字符集，返回待执行指令列表
        CmderList GetCmders(const std::string &commands) const noexcept;

    private:
        const std::unordered_map<char, Cmder> m_cmderMap{
            {'M', MoveCommand()},
            {'L', TurnLeftCommand()},
            {'R', TurnRightCommand()},
            {'F', FastCommand()},
            {'B', ReverseCommand()},
        };
    };
}
