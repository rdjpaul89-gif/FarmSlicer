#ifndef slic3r_GUI_PrintFarmManagerPanel_hpp_
#define slic3r_GUI_PrintFarmManagerPanel_hpp_

#include "Lazy.hpp"

#include <wx/panel.h>
#include <wx/timer.h>

class wxScrolledWindow;
class wxStaticText;
class wxPanel;
class wxWrapSizer;

namespace Slic3r {
namespace GUI {

class PrintFarmManagerPanel : public wxPanel, public LazyInstance<PrintFarmManagerPanel>
{
public:
    explicit PrintFarmManagerPanel(wxWindow* parent);
    ~PrintFarmManagerPanel() override;

    bool Show(bool show) override;
    void refresh_printers();

private:
    void on_refresh_timer(wxTimerEvent& event);

    wxStaticText*   m_summary{ nullptr };
    wxScrolledWindow* m_cards_scroll{ nullptr };
    wxPanel*        m_cards_container{ nullptr };
    wxWrapSizer*    m_cards_sizer{ nullptr };
    wxTimer         m_refresh_timer;
};

} // namespace GUI
} // namespace Slic3r

#endif
