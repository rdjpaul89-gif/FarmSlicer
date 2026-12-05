#include "FarmManagerPanel.hpp"

#include <wx/button.h>
#include <wx/colour.h>
#include <wx/font.h>
#include <wx/gauge.h>
#include <wx/panel.h>
#include <wx/event.h>
#include <wx/gdicmn.h>
#include <wx/sizer.h>
#include <wx/statbox.h>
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
    {"Creality K1 Max", "CoreXY • enclosed", "Idle (sample)", "No active job", 0, "24°C", "23°C"},
    {"RatRig V-Core 4.1 Hybrid", "CoreXY • hybrid", "Printing (sample)", "Calibration cube - demo", 62, "218°C", "60°C"},
    {"Bambu Lab H2D", "Dual-nozzle system", "Idle (sample)", "No active job", 0, "25°C", "24°C"},
    {"Bambu Lab X1 Carbon", "CoreXY • enclosed", "Printing (sample)", "Bracket set - demo", 34, "220°C", "55°C"}
}};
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

    auto* sample = new wxStaticText(this, wxID_ANY, "SAMPLE DATA  -  NOT CONNECTED");
    sample->SetForegroundColour(kOrange);
    sample->SetFont(sample->GetFont().Bold());
    heading->Add(sample, 0, wxALIGN_CENTER_VERTICAL | wxLEFT, FromDIP(12));
    root->Add(heading, 0, wxEXPAND | wxLEFT | wxRIGHT, FromDIP(24));

    auto* subtitle = new wxStaticText(this, wxID_ANY,
        "A read-only preview of your printer fleet. Values below are illustrative, not live telemetry.");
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
        card_sizer->Add(family, 0, wxLEFT | wxRIGHT | wxBOTTOM, FromDIP(14));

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

        auto* choose = new wxButton(card, wxID_ANY, "Select printer");
        choose->Bind(wxEVT_BUTTON, [this, i](wxCommandEvent&) { select_printer(i); });
        card_sizer->Add(choose, 0, wxALIGN_RIGHT | wxALL, FromDIP(12));

        card->SetSizer(card_sizer);
        card->SetMinSize(wxSize(-1, FromDIP(190)));
        grid->Add(card, 1, wxEXPAND);
    }
    root->Add(grid, 0, wxEXPAND | wxLEFT | wxRIGHT, FromDIP(24));

    root->AddSpacer(FromDIP(16));
    auto* compatibility = new wxPanel(this, wxID_ANY);
    compatibility->SetBackgroundColour(wxColour("#202327"));
    auto* compatibility_sizer = new wxBoxSizer(wxVERTICAL);
    auto* compat_title = new wxStaticText(compatibility, wxID_ANY, "JOB & COMPATIBILITY");
    compat_title->SetForegroundColour(kOrange);
    compat_title->SetFont(compat_title->GetFont().Bold());
    compatibility_sizer->Add(compat_title, 0, wxALL, FromDIP(14));

    m_selected_summary = new wxStaticText(compatibility, wxID_ANY,
        "Selected printer: Creality K1 Max");
    m_selected_summary->SetForegroundColour(kWhite);
    compatibility_sizer->Add(m_selected_summary, 0, wxLEFT | wxRIGHT | wxBOTTOM, FromDIP(8));

    auto* note = new wxStaticText(compatibility, wxID_ANY,
        "No job is loaded. Compatibility is not assessed in this preview. Before any future dispatch, "
        "the sliced job's printer, firmware, volume, nozzle, material, plate and toolpath assumptions "
        "must be validated against each target. Unknown or mismatched targets must be rejected.");
    note->SetForegroundColour(kMuted);
    note->Wrap(FromDIP(1000));
    compatibility_sizer->Add(note, 0, wxLEFT | wxRIGHT | wxBOTTOM, FromDIP(14));
    compatibility->SetSizer(compatibility_sizer);
    root->Add(compatibility, 0, wxEXPAND | wxLEFT | wxRIGHT, FromDIP(24));

    auto* footer = new wxStaticText(this, wxID_ANY,
        "Preview only  •  No printer connections  •  No upload, start, pause, stop or dispatch controls");
    footer->SetForegroundColour(kMuted);
    root->Add(footer, 0, wxLEFT | wxRIGHT | wxTOP | wxBOTTOM, FromDIP(24));

    SetSizer(root);
    SetMinSize(wxSize(FromDIP(760), FromDIP(520)));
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
