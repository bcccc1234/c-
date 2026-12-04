#include "Command.hpp"

namespace adas
{
    void MoveCommand::DoOperate(PoseHandler &poseHandler) const noexcept
    {
        if (poseHandler.IsFast()) poseHandler.Move();   // 加速：先走一格
        poseHandler.Move();                             // 正常：再走一格
    }

    void TurnLeftCommand::DoOperate(PoseHandler &poseHandler) const noexcept
    {
        if (poseHandler.IsFast()) poseHandler.Move();
        poseHandler.TurnLeft();
    }

    void TurnRightCommand::DoOperate(PoseHandler &poseHandler) const noexcept
    {
        if (poseHandler.IsFast()) poseHandler.Move();
        poseHandler.TurnRight();
    }

    void FastCommand::DoOperate(PoseHandler &poseHandler) const noexcept
    {
        poseHandler.Fast();
    }
}
