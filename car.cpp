#include "car.h"

#include <memory>
#include <new>

#include "Command.hpp"
#include "PoseHandler.hpp"

namespace adas
{
    namespace
    {
        // ExecutorImpl 现在只做两件事：解析命令字符串、调度命令对象
        // 车的数据和动作全部交给 PoseHandler
        class ExecutorImpl final : public Executor
        {
        public:
            explicit ExecutorImpl(const Pose &pose) noexcept : m_poseHandler(pose) {}
            ~ExecutorImpl() noexcept override = default;

            void Execute(const std::string &command) noexcept override;
            Pose Query(void) const noexcept override;

        private:
            PoseHandler m_poseHandler;
        };

        void ExecutorImpl::Execute(const std::string &command) noexcept
        {
            for (const auto &cmd : command)
            {
                std::unique_ptr<ICommand> cmder;

                if (cmd == 'M')      cmder = std::make_unique<MoveCommand>();
                else if (cmd == 'L') cmder = std::make_unique<TurnLeftCommand>();
                else if (cmd == 'R') cmder = std::make_unique<TurnRightCommand>();
                else if (cmd == 'F') cmder = std::make_unique<FastCommand>();

                if (cmder)
                {
                    cmder->DoOperate(m_poseHandler);
                }
            }
        }

        Pose ExecutorImpl::Query(void) const noexcept
        {
            return m_poseHandler.Query();
        }
    }

    Executor *Executor::NewExecutor(const Pose &pose) noexcept
    {
        return new (std::nothrow) ExecutorImpl(pose);
    }
}
