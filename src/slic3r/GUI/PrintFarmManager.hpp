#ifndef slic3r_GUI_PrintFarmManager_hpp_
#define slic3r_GUI_PrintFarmManager_hpp_

#include <string>
#include <vector>

namespace Slic3r {
namespace GUI {

// Values captured when a plate has finished slicing. These are deliberately
// explicit: a missing value must never be interpreted as compatibility.
struct PrintFarmFingerprint {
    std::string printer_model;
    std::string firmware_capabilities;
    int build_volume_x{0};
    int build_volume_y{0};
    int build_volume_z{0};
    std::string coordinate_system;
    std::string nozzle_configuration;
    std::string filament_and_material;
    std::string build_plate;
    std::string process_profile;
    std::string machine_start_gcode;
    std::string machine_end_gcode;
    std::string tool_and_extruder_mapping;
    std::string device_gcode_transformations;

    bool is_complete() const;
    std::vector<std::string> differences(const PrintFarmFingerprint& other) const;
};

struct PrintFarmTarget {
    std::string device_id;
    bool online{false};
    bool busy{false};
    bool has_validated_send_adapter{false};
    PrintFarmFingerprint fingerprint;
};

enum class PrintFarmCompatibility {
    Compatible,
    NeedsSeparateSlice,
    Unsupported,
    Offline,
    Busy,
    MissingInformation
};

struct PrintFarmCompatibilityResult {
    PrintFarmCompatibility status{PrintFarmCompatibility::MissingInformation};
    std::vector<std::string> differences;
    std::string explanation;
};

// Compare a target against the exact execution assumptions of a sliced job.
// This function performs no network operations and never sends a print.
PrintFarmCompatibilityResult check_print_farm_compatibility(
    const PrintFarmFingerprint& sliced_job,
    const PrintFarmTarget& target);

} // namespace GUI
} // namespace Slic3r

#endif
