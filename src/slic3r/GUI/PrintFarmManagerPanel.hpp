#ifndef slic3r_GUI_PrintFarmManagerPanel_hpp_
#define slic3r_GUI_PrintFarmManagerPanel_hpp_

#include <wx/panel.h>
#include <wx/timer.h>

#include "Lazy.hpp"

class wxListBox;
class wxStaticText;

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

    wxStaticText* m_summary{ nullptr };
    wxListBox*    m_printer_list{ nullptr };
    wxTimer       m_refresh_timer;
};

} // namespace GUI
} // namespace Slic3r

#endif
