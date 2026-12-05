#ifndef slic3r_GUI_FarmManagerPanel_hpp_
#define slic3r_GUI_FarmManagerPanel_hpp_

#include <cstddef>
#include <wx/panel.h>
#include <wx/stattext.h>
#include <vector>

namespace Slic3r { namespace GUI {

class FarmManagerPanel : public wxPanel
{
public:
    explicit FarmManagerPanel(wxWindow* parent);
    ~FarmManagerPanel() override = default;

private:
    void select_printer(std::size_t index);

    std::vector<wxStaticText*> m_selection_labels;
    wxStaticText* m_selected_summary{ nullptr };
};

}} // namespace Slic3r::GUI

#endif
