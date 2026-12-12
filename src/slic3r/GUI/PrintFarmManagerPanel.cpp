#include "PrintFarmManagerPanel.hpp"

#include "GUI_App.hpp"
#include "DeviceCore/DevManager.h"
#include "DeviceManager.hpp"
#include "I18N.hpp"
#include "libslic3r/Utils.hpp"

#include <wx/button.h>
#include <wx/listbox.h>
#include <wx/sizer.h>
#include <wx/stattext.h>
#include <wx/colour.h>
#include <wx/defs.h>
#include <wx/event.h>
#include <wx/font.h>
#include <wx/gdicmn.h>
#include <wx/panel.h>
#include <wx/string.h>
#include <wx/timer.h>

#include <map>
#include <string>

namespace Slic3r {
namespace GUI {

PrintFarmManagerPanel::PrintFarmManagerPanel(wxWindow* parent)
    : wxPanel(parent), m_refresh_timer(this)
{
    SetBackgroundColour(*wxWHITE);

    auto* root = new wxBoxSizer(wxVERTICAL);
    auto* heading = new wxBoxSizer(wxHORIZONTAL);

    auto* title = new wxStaticText(this, wxID_ANY, _L("Printer farm"));
    wxFont title_font = title->GetFont();
    title_font.SetWeight(wxFONTWEIGHT_BOLD);
    title_font.SetPointSize(title_font.GetPointSize() + 3);
    title->SetFont(title_font);

    auto* refresh = new wxButton(this, wxID_ANY, _L("Refresh printers"));
    refresh->SetBackgroundColour(wxColour("#FF7A1A"));
    refresh->SetForegroundColour(*wxWHITE);
    refresh->Bind(wxEVT_BUTTON, [this](wxCommandEvent&) { refresh_printers(); });

    heading->Add(title, 1, wxALIGN_CENTER_VERTICAL | wxALL, FromDIP(12));
    heading->Add(refresh, 0, wxALIGN_CENTER_VERTICAL | wxALL, FromDIP(12));
    root->Add(heading, 0, wxEXPAND);

    m_summary = new wxStaticText(this, wxID_ANY, _L("Looking for printers…"));
    root->Add(m_summary, 0, wxLEFT | wxRIGHT | wxBOTTOM, FromDIP(12));

    m_printer_list = new wxListBox(this, wxID_ANY);
    root->Add(m_printer_list, 1, wxEXPAND | wxLEFT | wxRIGHT | wxBOTTOM, FromDIP(12));

    auto* note = new wxStaticText(this, wxID_ANY,
        _L("This first version shows printers already discovered by Open Print Studio. "
           "Job dispatch will remain disabled until a printer-specific send adapter is validated."));
    note->Wrap(FromDIP(900));
    note->SetForegroundColour(wxColour("#666666"));
    root->Add(note, 0, wxLEFT | wxRIGHT | wxBOTTOM, FromDIP(12));

    SetSizer(root);
    Bind(wxEVT_TIMER, &PrintFarmManagerPanel::on_refresh_timer, this);
    refresh_printers();
}

PrintFarmManagerPanel::~PrintFarmManagerPanel()
{
    m_refresh_timer.Stop();
}

bool PrintFarmManagerPanel::Show(bool show)
{
    if (show) {
        refresh_printers();
        if (!m_refresh_timer.IsRunning())
            m_refresh_timer.Start(5000);
    } else {
        m_refresh_timer.Stop();
    }
    return wxPanel::Show(show);
}

void PrintFarmManagerPanel::on_refresh_timer(wxTimerEvent&)
{
    refresh_printers();
}

void PrintFarmManagerPanel::refresh_printers()
{
    m_printer_list->Freeze();
    m_printer_list->Clear();

    DeviceManager* manager = wxGetApp().getDeviceManager();
    if (manager == nullptr) {
        m_summary->SetLabel(_L("Printer discovery is not available yet."));
        m_printer_list->Thaw();
        return;
    }

    std::map<std::string, MachineObject*> printers;
    const std::string agent_id = manager->get_current_printer_agent_id();

    // Include machines discovered by the active printer agent and paired local machines.
    for (const auto& entry : manager->get_my_machine_list(agent_id))
        if (entry.second != nullptr)
            printers[entry.first] = entry.second;
    for (const auto& entry : manager->get_local_machinelist())
        if (entry.second != nullptr &&
            (agent_id.empty() || entry.second->printer_agent_id.empty() || entry.second->printer_agent_id == agent_id))
            printers[entry.first] = entry.second;

    for (const auto& entry : printers) {
        MachineObject* printer = entry.second;
        const wxString name = from_u8(printer->get_dev_name());
        const wxString model = printer->get_printer_type_display_str();
        wxString state;
        if (printer->is_in_printing())
            state = _L("Printing");
        else if (printer->is_connected())
            state = _L("Connected · Idle");
        else if (printer->is_online())
            state = _L("Online · Not connected");
        else
            state = _L("Offline");

        const wxString label = wxString::Format("%s  —  %s  —  %s",
            name, model.IsEmpty() ? _L("Unknown model") : model, state);
        m_printer_list->Append(label);
    }

    if (printers.empty())
        m_summary->SetLabel(_L("No printers discovered. Connect or pair a printer, then refresh."));
    else
        m_summary->SetLabel(wxString::Format(_L("%llu printer(s) discovered"),
            static_cast<unsigned long long>(printers.size())));
    m_printer_list->Thaw();
    Layout();
}

} // namespace GUI
} // namespace Slic3r
