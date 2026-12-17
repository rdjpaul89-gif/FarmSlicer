#include "PrintFarmManagerPanel.hpp"

#include "GUI_App.hpp"
#include "DeviceCore/DevManager.h"
#include "DeviceManager.hpp"
#include "I18N.hpp"
#include "libslic3r/Utils.hpp"
#include "wxExtensions.hpp"

#include <wx/button.h>
#include <wx/colour.h>
#include <wx/defs.h>
#include <wx/event.h>
#include <wx/font.h>
#include <wx/gdicmn.h>
#include <wx/panel.h>
#include <wx/scrolwin.h>
#include <wx/sizer.h>
#include <wx/statbmp.h>
#include <wx/stattext.h>
#include <wx/string.h>
#include <wx/timer.h>
#include <wx/wrapsizer.h>

#include <algorithm>
#include <chrono>
#include <map>
#include <string>

namespace Slic3r {
namespace GUI {

namespace {

wxString printer_status(MachineObject& printer)
{
    // A cached print state must not make a disconnected printer look active.
    if (!printer.is_connected()) {
        if (printer.is_connecting())
            return _L("Connecting");
        if (printer.is_online())
            return _L("Online · Not connected");
        return _L("Offline");
    }
    if (printer.is_in_printing_pause())
        return _L("Paused");
    if (printer.is_in_printing())
        return _L("Printing");
    return _L("Connected · Idle");
}

wxColour printer_status_colour(MachineObject& printer)
{
    if (!printer.is_connected())
        return wxColour("#777777");
    if (printer.is_in_printing_pause())
        return wxColour("#C85A0C");
    if (printer.is_in_printing())
        return wxColour("#FF7A1A");
    return wxColour("#363636");
}

void add_printer_card(wxWindow* parent, wxSizer* cards_sizer, MachineObject* printer)
{
    if (!printer)
        return;

    auto* card = new wxPanel(parent, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxBORDER_SIMPLE);
    card->SetBackgroundColour(wxColour("#FFFFFF"));
    card->SetForegroundColour(wxColour("#242424"));
    card->SetMinSize(wxSize(parent->FromDIP(360), parent->FromDIP(164)));

    auto* card_layout = new wxBoxSizer(wxHORIZONTAL);
    auto* artwork_layout = new wxBoxSizer(wxVERTICAL);
    auto* details_layout = new wxBoxSizer(wxVERTICAL);

    wxBitmap artwork;
    try {
        // MachineObject currently returns this resource path with Windows
        // separators on every platform; normalize it before the bitmap loader.
        std::string thumbnail_name = printer->get_printer_thumbnail_img_str();
        std::replace(thumbnail_name.begin(), thumbnail_name.end(), static_cast<char>(92), '/');
        ScalableBitmap thumbnail(parent, thumbnail_name, 112);
        if (thumbnail.bmp().IsOk())
            artwork = thumbnail.bmp();
    } catch (...) {
        // Some third-party printer profiles do not ship a thumbnail. Use the
        // standard printer artwork instead of hiding the card.
        try {
            ScalableBitmap fallback(parent, "printer_thumbnail", 112);
            if (fallback.bmp().IsOk())
                artwork = fallback.bmp();
        } catch (...) {
            // Keep the card usable even if the generic artwork is unavailable.
        }
    }

    auto* image = new wxStaticBitmap(card, wxID_ANY, artwork);
    artwork_layout->AddStretchSpacer(1);
    artwork_layout->Add(image, 0, wxALIGN_CENTER | wxALL, parent->FromDIP(8));
    artwork_layout->AddStretchSpacer(1);

    wxString name = wxString::FromUTF8(printer->get_dev_name().c_str());
    if (name.IsEmpty())
        name = _L("Unnamed printer");

    wxString model = printer->get_printer_type_display_str();
    if (model.IsEmpty() || model == "Unknown")
        model = _L("Unknown model");

    auto* name_label = new wxStaticText(card, wxID_ANY, name);
    wxFont name_font = name_label->GetFont();
    name_font.SetWeight(wxFONTWEIGHT_BOLD);
    name_font.SetPointSize(name_font.GetPointSize() + 1);
    name_label->SetFont(name_font);
    name_label->SetForegroundColour(wxColour("#242424"));

    auto* model_label = new wxStaticText(card, wxID_ANY, model);
    model_label->SetForegroundColour(wxColour("#666666"));

    const wxString status = printer_status(*printer);
    auto* status_label = new wxStaticText(card, wxID_ANY, status);
    status_label->SetForegroundColour(printer_status_colour(*printer));
    wxFont status_font = status_label->GetFont();
    status_font.SetWeight(wxFONTWEIGHT_BOLD);
    status_label->SetFont(status_font);

    details_layout->Add(name_label, 0, wxBOTTOM, parent->FromDIP(4));
    details_layout->Add(model_label, 0, wxBOTTOM, parent->FromDIP(10));
    details_layout->Add(status_label, 0, wxBOTTOM, parent->FromDIP(6));

    // Do not show a stale or default zero percentage for an offline printer.
    // A percentage is meaningful only while a live connection and print state
    // are both present and the device has supplied a telemetry update.
    const bool has_live_progress =
        printer->is_connected() &&
        printer->is_in_printing() &&
        printer->last_update_time != std::chrono::system_clock::time_point{} &&
        printer->mc_print_percent >= 0 &&
        printer->mc_print_percent <= 100;
    if (has_live_progress) {
        auto* progress = new wxStaticText(card, wxID_ANY,
            wxString::Format(_L("Print progress: %d%%"), printer->mc_print_percent));
        progress->SetForegroundColour(wxColour("#363636"));
        details_layout->Add(progress, 0, wxBOTTOM, parent->FromDIP(4));
    }

    card_layout->Add(artwork_layout, 0, wxEXPAND | wxALL, parent->FromDIP(6));
    card_layout->Add(details_layout, 1, wxALIGN_CENTER_VERTICAL | wxALL, parent->FromDIP(10));
    card->SetSizer(card_layout);
    cards_sizer->Add(card, 0, wxEXPAND | wxALL, parent->FromDIP(6));
}

} // namespace

PrintFarmManagerPanel::PrintFarmManagerPanel(wxWindow* parent)
    : wxPanel(parent), m_refresh_timer(this)
{
    SetBackgroundColour(wxColour("#FFFFFF"));

    auto* root = new wxBoxSizer(wxVERTICAL);
    auto* heading = new wxBoxSizer(wxHORIZONTAL);

    auto* title = new wxStaticText(this, wxID_ANY, _L("Printer farm"));
    wxFont title_font = title->GetFont();
    title_font.SetWeight(wxFONTWEIGHT_BOLD);
    title_font.SetPointSize(title_font.GetPointSize() + 3);
    title->SetForegroundColour(wxColour("#242424"));
    title->SetFont(title_font);

    auto* refresh = new wxButton(this, wxID_ANY, _L("Refresh printers"));
    refresh->SetBackgroundColour(wxColour("#FF7A1A"));
    refresh->SetForegroundColour(*wxWHITE);
    refresh->Bind(wxEVT_BUTTON, [this](wxCommandEvent&) { refresh_printers(); });

    heading->Add(title, 1, wxALIGN_CENTER_VERTICAL | wxALL, FromDIP(12));
    heading->Add(refresh, 0, wxALIGN_CENTER_VERTICAL | wxALL, FromDIP(12));
    root->Add(heading, 0, wxEXPAND);

    m_summary = new wxStaticText(this, wxID_ANY, _L("Looking for printers…"));
    m_summary->SetForegroundColour(wxColour("#363636"));
    root->Add(m_summary, 0, wxLEFT | wxRIGHT | wxBOTTOM, FromDIP(12));

    m_cards_scroll = new wxScrolledWindow(this, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxVSCROLL);
    m_cards_scroll->SetBackgroundColour(wxColour("#FFFFFF"));
    m_cards_scroll->SetScrollRate(0, FromDIP(12));

    m_cards_container = new wxPanel(m_cards_scroll);
    m_cards_container->SetBackgroundColour(wxColour("#FFFFFF"));
    m_cards_sizer = new wxWrapSizer(wxHORIZONTAL);
    m_cards_container->SetSizer(m_cards_sizer);

    auto* scroll_layout = new wxBoxSizer(wxVERTICAL);
    scroll_layout->Add(m_cards_container, 1, wxEXPAND);
    m_cards_scroll->SetSizer(scroll_layout);
    root->Add(m_cards_scroll, 1, wxEXPAND | wxLEFT | wxRIGHT | wxBOTTOM, FromDIP(6));

    auto* note = new wxStaticText(this, wxID_ANY,
        _L("Cards remain visible for printers already discovered or paired, even while they are offline. "
           "Live progress appears only when the printer is connected and reporting a print."));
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
    if (m_cards_sizer)
        m_cards_sizer->Clear(true);

    DeviceManager* manager = wxGetApp().getDeviceManager();
    if (manager == nullptr) {
        m_summary->SetLabel(_L("Printer discovery is not available yet."));
        if (m_cards_container)
            m_cards_container->Layout();
        if (m_cards_scroll)
            m_cards_scroll->FitInside();
        Layout();
        return;
    }

    std::map<std::string, MachineObject*> printers;
    const std::string agent_id = manager->get_current_printer_agent_id();

    // Include cloud-account devices and paired LAN devices. The manager keeps
    // paired LAN entries in its local list while they are disconnected, so the
    // card does not depend on a live printer connection.
    for (const auto& entry : manager->get_my_machine_list(agent_id))
        if (entry.second != nullptr)
            printers[entry.first] = entry.second;
    for (const auto& entry : manager->get_local_machinelist())
        if (entry.second != nullptr &&
            (agent_id.empty() || entry.second->printer_agent_id == agent_id) &&
            entry.second->has_access_right() &&
            entry.second->is_avaliable() &&
            entry.second->is_lan_mode_printer())
            printers[entry.first] = entry.second;

    for (const auto& entry : printers)
        add_printer_card(m_cards_container, m_cards_sizer, entry.second);

    if (printers.empty())
        m_summary->SetLabel(_L("No saved or discovered printers are available yet. Pair or discover a printer, then refresh."));
    else
        m_summary->SetLabel(wxString::Format(_L("%llu printer(s) in your farm"),
            static_cast<unsigned long long>(printers.size())));

    m_cards_container->Layout();
    m_cards_scroll->FitInside();
    Layout();
}

} // namespace GUI
} // namespace Slic3r
