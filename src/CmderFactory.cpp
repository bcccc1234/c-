#include "CmderFactory.hpp"

namespace adas
{
    CmderList CmderFactory::GetCmders(const std::string &commands) const noexcept
    {
        CmderList cmders;

        for (const auto &cmd : commands)
        {
            const auto it = m_cmderMap.find(cmd);
            if (it != m_cmderMap.end())
            {
                cmders.push_back(it->second);
            }
        }

        return cmders;
    }
}
