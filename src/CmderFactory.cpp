#include "CmderFactory.hpp"

namespace adas
{
    namespace
    {
        using CmderMap = std::unordered_map<char, Cmder>;

        // 按当前状态走一格：倒车状态后退，否则前进
        void Step(PoseHandler &poseHandler) noexcept
        {
            if (poseHandler.IsReverse()) poseHandler.Backward();
            else                         poseHandler.Forward();
        }

        // 按当前状态走两格（一格一格走）
        void StepTwice(PoseHandler &poseHandler) noexcept
        {
            if (poseHandler.IsReverse()) poseHandler.Backward(2);
            else                         poseHandler.Forward(2);
        }

        // Normal：普通车，现有实验2/3的行为
        CmderMap MakeNormalMap()
        {
            return {
                {'M', MoveCommand()},
                {'L', TurnLeftCommand()},
                {'R', TurnRightCommand()},
                {'F', FastCommand()},
                {'B', ReverseCommand()},
            };
        }

        // Bus：L/R 先前进一格再转向；加速时 M/L/R 多走一格
        CmderMap MakeBusMap()
        {
            return {
                {'M', [](PoseHandler &poseHandler) noexcept
                 {
                     if (poseHandler.IsFast()) Step(poseHandler);
                     Step(poseHandler);
                 }},
                {'L', [](PoseHandler &poseHandler) noexcept
                 {
                     if (poseHandler.IsFast()) Step(poseHandler);
                     Step(poseHandler);
                     if (poseHandler.IsReverse()) poseHandler.TurnRight();
                     else                         poseHandler.TurnLeft();
                 }},
                {'R', [](PoseHandler &poseHandler) noexcept
                 {
                     if (poseHandler.IsFast()) Step(poseHandler);
                     Step(poseHandler);
                     if (poseHandler.IsReverse()) poseHandler.TurnLeft();
                     else                         poseHandler.TurnRight();
                 }},
                {'F', FastCommand()},
                {'B', ReverseCommand()},
            };
        }

        // SportsCar：M 一次走两格；L/R 先转向再前进一格；加速时距离翻倍
        CmderMap MakeSportsCarMap()
        {
            return {
                {'M', [](PoseHandler &poseHandler) noexcept
                 {
                     if (poseHandler.IsFast()) StepTwice(poseHandler);
                     StepTwice(poseHandler);
                 }},
                {'L', [](PoseHandler &poseHandler) noexcept
                 {
                     if (poseHandler.IsFast()) Step(poseHandler);
                     if (poseHandler.IsReverse()) poseHandler.TurnRight();
                     else                         poseHandler.TurnLeft();
                     Step(poseHandler);
                 }},
                {'R', [](PoseHandler &poseHandler) noexcept
                 {
                     if (poseHandler.IsFast()) Step(poseHandler);
                     if (poseHandler.IsReverse()) poseHandler.TurnLeft();
                     else                         poseHandler.TurnRight();
                     Step(poseHandler);
                 }},
                {'F', FastCommand()},
                {'B', ReverseCommand()},
            };
        }
    }

    CmderFactory::CmderFactory() noexcept
        : m_normalMap(MakeNormalMap()),
          m_busMap(MakeBusMap()),
          m_sportsCarMap(MakeSportsCarMap())
    {
    }

    CmderList CmderFactory::GetCmders(const std::string &commands, CarType type) const noexcept
    {
        const auto &cmderMap = (type == CarType::Bus) ? m_busMap
                             : (type == CarType::SportsCar) ? m_sportsCarMap
                             : m_normalMap;

        CmderList cmders;

        for (const auto &cmd : commands)
        {
            const auto it = cmderMap.find(cmd);
            if (it != cmderMap.end())
            {
                cmders.push_back(it->second);
            }
        }

        return cmders;
    }
}
