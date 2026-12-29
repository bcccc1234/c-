#include "car.h"

#include <algorithm>
#include <new>

#include "CmderFactory.hpp"
#include "PoseHandler.hpp"
#include "Singleton.hpp"

namespace adas
{
    namespace
    {
        // ExecutorImpl 只做两件事：取指令列表、按顺序执行
        class ExecutorImpl final : public Executor
        {
        public:
            explicit ExecutorImpl(const Pose &pose, CarType type) noexcept
                : m_poseHandler(pose), m_carType(type)
            {
            }
            ~ExecutorImpl() noexcept override = default;

            void Execute(const std::string &command) noexcept override;
            Pose Query(void) const noexcept override;

        private:
            PoseHandler m_poseHandler;
            CarType m_carType{CarType::Normal};
        };

        void ExecutorImpl::Execute(const std::string &command) noexcept
        {
            const auto cmders =
                Singleton<CmderFactory>::Instance().GetCmders(command, m_carType);

            std::for_each(
                cmders.begin(),
                cmders.end(),
                [this](const Cmder &cmder) noexcept { cmder(m_poseHandler); });
        }

        Pose ExecutorImpl::Query(void) const noexcept
        {
            return m_poseHandler.Query();
        }
    }

    Executor *Executor::NewExecutor(const Pose &pose, CarType type) noexcept
    {
        return new (std::nothrow) ExecutorImpl(pose, type);
    }
}
