#include "FarmManagerPanel.hpp"

#include <wx/button.h>
#include <wx/colour.h>
#include <wx/font.h>
#include <wx/gauge.h>
#include <wx/panel.h>
#include <wx/event.h>
#include <wx/gdicmn.h>
#include <wx/sizer.h>
#include <wx/stattext.h>

#include <array>
#include <cstddef>

namespace Slic3r { namespace GUI {

namespace {
const wxColour kOrange("#FF7A1A");
const wxColour kCharcoal("#25282C");
const wxColour kPanel("#30343A");
const wxColour kMuted("#AEB4BC");
const wxColour kWhite("#FFFFFF");

struct PreviewPrinter {
    const char* name;
    const char* family;
    const char* state;
    const char* activity;
    int progress;
    const char* nozzle;
    const char* bed;
};

const std::array<PreviewPrinter, 4> kPrinters{{
    {"Creality K1 Max", "CoreXY • enclosed", "Not connected", "No live job data", 0, "—", "—"},
    {"RatRig V-Core 4.1 Hybrid", "CoreXY • hybrid", "Not connected", "No live job data", 0, "—", "—"},
    {"Bambu Lab H2D", "Dual-nozzle system", "Not connected", "No live job data", 0, "—", "—"},
    {"Bambu Lab X1 Carbon", "CoreXY • enclosed", "Not connected", "No live job data", 0, "—", "—"}
}};

wxButton* make_unavailable_button(wxWindow* parent, const wxString& label, const wxString& reason)
{
    auto* button = new wxButton(parent, wxID_ANY, label);
    button->Disable();
    button->SetToolTip(reason);
    return button;
}
}

FarmManagerPanel::FarmManagerPanel(wxWindow* parent)
    : wxPanel(parent, wxID_ANY)
{
    SetBackgroundColour(kCharcoal);

    auto* root = new wxBoxSizer(wxVERTICAL);
    root->AddSpacer(FromDIP(22));

    auto* heading = new wxBoxSizer(wxHORIZONTAL);
    auto* title = new wxStaticText(this, wxID_ANY, "Open Print Studio  /  Farm Manager");
    title->SetForegroundColour(kWhite);
    title->SetFont(title->GetFont().Bold().Scale(1.35));
    heading->Add(title, 1, wxALIGN_CENTER_VERTICAL);

    auto* sample = new wxStaticText(this, wxID_ANY, "CONNECTIONS NOT CONFIGURED");
    sample->SetForegroundColour(kOrange);
    sample->SetFont(sample->GetFont().Bold());
    heading->Add(sample, 0, wxALIGN_CENTER_VERTICAL | wxLEFT, FromDIP(12));
    root->Add(heading, 0, wxEXPAND | wxLEFT | wxRIGHT, FromDIP(24));

    auto* subtitle = new wxStaticText(this, wxID_ANY,
        "Printer controls are arranged below. Connectors are not yet enabled; no live printer commands are sent.");
    subtitle->SetForegroundColour(kMuted);
    root->Add(subtitle, 0, wxLEFT | wxRIGHT | wxTOP, FromDIP(8));
    root->AddSpacer(FromDIP(18));

    auto* grid = new wxGridSizer(2, FromDIP(14), FromDIP(14));
    for (std::size_t i = 0; i < kPrinters.size(); ++i) {
        const auto& printer = kPrinters[i];
        auto* card = new wxPanel(this, wxID_ANY);
        card->SetBackgroundColour(kPanel);
        auto* card_sizer = new wxBoxSizer(wxVERTICAL);

        auto* top = new wxBoxSizer(wxHORIZONTAL);
        auto* name = new wxStaticText(card, wxID_ANY, wxString::FromUTF8(printer.name));
        name->SetForegroundColour(kWhite);
        name->SetFont(name->GetFont().Bold().Scale(1.08));
        top->Add(name, 1, wxALIGN_CENTER_VERTICAL);
        auto* selected = new wxStaticText(card, wxID_ANY, i == 0 ? "SELECTED" : "");
        selected->SetForegroundColour(kOrange);
        selected->SetFont(selected->GetFont().Bold());
        m_selection_labels.push_back(selected);
        top->Add(selected, 0, wxALIGN_CENTER_VERTICAL | wxLEFT, FromDIP(8));
        card_sizer->Add(top, 0, wxEXPAND | wxALL, FromDIP(14));

        auto* family = new wxStaticText(card, wxID_ANY, wxString::FromUTF8(printer.family));
        family->SetForegroundColour(kMuted);
        card_sizer->Add(family, 0, wxLEFT | wxRIGHT | wxBOTTOM, FromDIP(10));

        auto* state = new wxStaticText(card, wxID_ANY,
            wxString::FromUTF8(printer.state) + "  |  " + wxString::FromUTF8(printer.activity));
        state->SetForegroundColour(kWhite);
        card_sizer->Add(state, 0, wxLEFT | wxRIGHT | wxBOTTOM, FromDIP(10));

        auto* progress = new wxGauge(card, wxID_ANY, 100, wxDefaultPosition, wxDefaultSize, wxGA_HORIZONTAL);
        progress->SetValue(printer.progress);
        card_sizer->Add(progress, 0, wxEXPAND | wxLEFT | wxRIGHT, FromDIP(14));

        auto* metrics = new wxStaticText(card, wxID_ANY, wxString::Format(
            "Job progress: %d%%     Nozzle: %s     Bed: %s",
            printer.progress, printer.nozzle, printer.bed));
        metrics->SetForegroundColour(kMuted);
        card_sizer->Add(metrics, 0, wxLEFT | wxRIGHT | wxTOP, FromDIP(10));

        // Keep connection and job actions together on each printer card.
        // They remain disabled until a real, validated printer adapter is connected.
        auto* controls = new wxBoxSizer(wxHORIZONTAL);
        auto* connect = make_unavailable_button(card, "Connect", "Connection setup will be enabled when this printer's adapter is implemented.");
        auto* pause = make_unavailable_button(card, "Pause", "Unavailable: printer is not connected.");
        auto* resume = make_unavailable_button(card, "Resume", "Unavailable: printer is not connected.");
        auto* stop = make_unavailable_button(card, "Stop", "Unavailable: printer is not connected.");
        controls->Add(connect, 1, wxRIGHT, FromDIP(6));
        controls->Add(pause, 1, wxRIGHT, FromDIP(6));
        controls->Add(resume, 1, wxRIGHT, FromDIP(6));
        controls->Add(stop, 1);
        card_sizer->Add(controls, 0, wxEXPAND | wxLEFT | wxRIGHT | wxTOP, FromDIP(12));

        auto* choose = new wxButton(card, wxID_ANY, "Select printer");
        choose->Bind(wxEVT_BUTTON, [this, i](wxCommandEvent&) { select_printer(i); });
        card_sizer->Add(choose, 0, wxALIGN_RIGHT | wxALL, FromDIP(12));

        card->SetSizer(card_sizer);
        card->SetMinSize(wxSize(-1, FromDIP(220)));
        grid->Add(card, 1, wxEXPAND);
    }
    root->Add(grid, 0, wxEXPAND | wxLEFT | wxRIGHT, FromDIP(24));

    root->AddSpacer(FromDIP(16));
    auto* job_panel = new wxPanel(this, wxID_ANY);
    job_panel->SetBackgroundColour(wxColour("#202327"));
    auto* job_sizer = new wxBoxSizer(wxVERTICAL);
    auto* job_title = new wxStaticText(job_panel, wxID_ANY, "JOB QUEUE & COMPATIBILITY");
    job_title->SetForegroundColour(kOrange);
    job_title->SetFont(job_title->GetFont().Bold());
    job_sizer->Add(job_title, 0, wxALL, FromDIP(14));

    m_selected_summary = new wxStaticText(job_panel, wxID_ANY,
        "Selected printer: Creality K1 Max");
    m_selected_summary->SetForegroundColour(kWhite);
    job_sizer->Add(m_selected_summary, 0, wxLEFT | wxRIGHT | wxBOTTOM, FromDIP(8));

    auto* job_status = new wxStaticText(job_panel, wxID_ANY,
        "No job loaded. Start Print and Send to Farm will appear here after job validation is connected.");
    job_status->SetForegroundColour(kMuted);
    job_status->Wrap(FromDIP(1000));
    job_sizer->Add(job_status, 0, wxLEFT | wxRIGHT | wxBOTTOM, FromDIP(10));

    auto* dispatch_controls = new wxBoxSizer(wxHORIZONTAL);
    dispatch_controls->Add(make_unavailable_button(job_panel, "Load job", "Job loading is not implemented yet."), 0, wxRIGHT, FromDIP(8));
    dispatch_controls->Add(make_unavailable_button(job_panel, "Check compatibility", "Compatibility checks must be connected to the selected printer's live configuration."), 0, wxRIGHT, FromDIP(8));
    dispatch_controls->Add(make_unavailable_button(job_panel, "Send to printer", "Dispatch is disabled until compatibility and printer adapters are validated."), 0);
    job_sizer->Add(dispatch_controls, 0, wxLEFT | wxRIGHT | wxBOTTOM, FromDIP(14));
    job_panel->SetSizer(job_sizer);
    root->Add(job_panel, 0, wxEXPAND | wxLEFT | wxRIGHT, FromDIP(24));

    auto* footer = new wxStaticText(this, wxID_ANY,
        "Demo layout only • No live telemetry • All connection, job and motion controls are intentionally disabled");
    footer->SetForegroundColour(kMuted);
    root->Add(footer, 0, wxLEFT | wxRIGHT | wxTOP | wxBOTTOM, FromDIP(24));

    SetSizer(root);
    SetMinSize(wxSize(FromDIP(760), FromDIP(560)));
    Layout();
}

void FarmManagerPanel::select_printer(std::size_t index)
{
    if (index >= m_selection_labels.size())
        return;
    for (std::size_t i = 0; i < m_selection_labels.size(); ++i)
        m_selection_labels[i]->SetLabel(i == index ? "SELECTED" : "");
    m_selected_summary->SetLabel(wxString("Selected printer: ") + wxString::FromUTF8(kPrinters[index].name));
    Layout();
}

}} // namespace Slic3r::GUI
