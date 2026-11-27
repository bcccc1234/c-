#include "car.h"

#include <new>

namespace adas
{
    namespace
    {
        class ExecutorImpl final : public Executor
        {
        public:
            explicit ExecutorImpl(const Pose &pose) noexcept : m_pose(pose) {}
            ~ExecutorImpl() noexcept override = default;

            void Execute(const std::string &command) noexcept override;
            Pose Query(void) const noexcept override;

        private:
            Pose m_pose;
        };
        void ExecutorImpl::Execute(const std::string &command) noexcept
        {
            for(const auto& cmd : command)//size_t i=0;i<command.size();i++
            {
                if(cmd=='M')
                {
                    if(m_pose.heading=='E')
                    {
                        m_pose.x++;
                    }
                    else if(m_pose.heading=='W')
                    {
                        m_pose.x--;
                    }
                    else if(m_pose.heading=='N')
                    {
                        m_pose.y++;
                    }
                    else if(m_pose.heading=='S')
                    {
                        m_pose.y--;
                    }
                }
                else if(cmd=='L')
                {
                    if(m_pose.heading=='E')
                    {
                        m_pose.heading='N';
                    }
                    else if(m_pose.heading=='W')
                    {
                        m_pose.heading='S';
                    }
                    else if(m_pose.heading=='N')
                    {
                        m_pose.heading='W';
                    }
                    else if(m_pose.heading=='S')
                    {
                        m_pose.heading='E';
                    }
                }
                else if(cmd=='R')
                {
                    if(m_pose.heading=='E')
                    {
                        m_pose.heading='S';
                    }
                    else if(m_pose.heading=='W')
                    {
                        m_pose.heading='N';
                    }
                    else if(m_pose.heading=='N')
                    {
                        m_pose.heading='E';
                    }
                    else if(m_pose.heading=='S')
                    {
                        m_pose.heading='W';
                    }
                }  
            }
        }

        Pose ExecutorImpl::Query(void) const noexcept
        {
            return m_pose;
        }

    } 
    Executor *Executor::NewExecutor(const Pose &pose) noexcept
    {
        return new (std::nothrow) ExecutorImpl(pose);
    }
} 