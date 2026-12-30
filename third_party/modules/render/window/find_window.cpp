#include "find_window.hpp"

BOOL m_class::m_overlay::m_hijack( )
{
    
    ADVANCED_PRINT();
    D11Overlay = FindWindowA( (hash_str("Chrome_WidgetWin_1" )), (hash_str("Discord Overlay") ) );
    if ( !D11Overlay ) return false;

    return true;
}