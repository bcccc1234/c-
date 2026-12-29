#include "PoseHandler.hpp"

namespace adas
{
    namespace
    {
        // 顺时针方向表：编号 0~3 对应 N/E/S/W
        constexpr char kHeadings[] = "NESW";

        // 每个方向走一格的坐标偏移，按编号索引
        constexpr int kDx[] = {0, 1, 0, -1};
        constexpr int kDy[] = {1, 0, -1, 0};

        // 字符 -> 编号；非法字符兜底按 N 处理
        int ToIndex(char heading) noexcept
        {
            for (int i = 0; i < 4; ++i)
            {
                if (kHeadings[i] == heading)
                {
                    return i;
                }
            }
            return 0;
        }
    }

    PoseHandler::PoseHandler(const Pose &pose) noexcept
        : m_x(pose.x), m_y(pose.y), m_heading(ToIndex(pose.heading))
    {
    }

    void PoseHandler::Forward(int steps) noexcept
    {
        for (int i = 0; i < steps; ++i)
        {
            m_x += kDx[m_heading];
            m_y += kDy[m_heading];
        }
    }

    void PoseHandler::Backward(int steps) noexcept
    {
        for (int i = 0; i < steps; ++i)
        {
            m_x -= kDx[m_heading];
            m_y -= kDy[m_heading];
        }
    }

    void PoseHandler::TurnLeft() noexcept
    {
        m_heading = (m_heading + 3) % 4;   // 左转 = 逆时针一格
    }

    void PoseHandler::TurnRight() noexcept
    {
        m_heading = (m_heading + 1) % 4;   // 右转 = 顺时针一格
    }

    void PoseHandler::Fast() noexcept
    {
        m_speed = !m_speed;
    }

    void PoseHandler::Reverse() noexcept
    {
        m_reverse = !m_reverse;
    }

    bool PoseHandler::IsFast() const noexcept
    {
        return m_speed;
    }

    bool PoseHandler::IsReverse() const noexcept
    {
        return m_reverse;
    }

    Pose PoseHandler::Query() const noexcept
    {
        return Pose{m_x, m_y, kHeadings[m_heading]};   // 编号 -> 字符
    }
}
