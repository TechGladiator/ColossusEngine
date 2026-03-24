#pragma once

namespace Colossus
{
    class ConsolePanel
    {
    public:
        void OnImGuiRender();

    private:
        bool m_AutoScroll = true;
    };
}
