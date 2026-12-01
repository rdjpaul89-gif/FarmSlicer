#include "PrintFarmManager.hpp"

#include <vector>

namespace Slic3r {
namespace GUI {

bool PrintFarmFingerprint::is_complete() const
{
    return !printer_model.empty()
        && !firmware_capabilities.empty()
        && build_volume_x > 0 && build_volume_y > 0 && build_volume_z > 0
        && !coordinate_system.empty()
        && !nozzle_configuration.empty()
        && !filament_and_material.empty()
        && !build_plate.empty()
        && !process_profile.empty()
        && !machine_start_gcode.empty()
        && !machine_end_gcode.empty()
        && !tool_and_extruder_mapping.empty()
        && !device_gcode_transformations.empty();
}

std::vector<std::string> PrintFarmFingerprint::differences(
    const PrintFarmFingerprint& other) const
{
    std::vector<std::string> result;
    if (printer_model != other.printer_model) result.emplace_back("printer model");
    if (firmware_capabilities != other.firmware_capabilities) result.emplace_back("firmware capabilities");
    if (build_volume_x != other.build_volume_x
        || build_volume_y != other.build_volume_y
        || build_volume_z != other.build_volume_z) result.emplace_back("build volume");
    if (coordinate_system != other.coordinate_system) result.emplace_back("coordinate system");
    if (nozzle_configuration != other.nozzle_configuration) result.emplace_back("nozzle configuration");
    if (filament_and_material != other.filament_and_material) result.emplace_back("filament and material");
    if (build_plate != other.build_plate) result.emplace_back("build plate");
    if (process_profile != other.process_profile) result.emplace_back("process profile");
    if (machine_start_gcode != other.machine_start_gcode) result.emplace_back("machine start G-code");
    if (machine_end_gcode != other.machine_end_gcode) result.emplace_back("machine end G-code");
    if (tool_and_extruder_mapping != other.tool_and_extruder_mapping) result.emplace_back("tool / extruder mapping");
    if (device_gcode_transformations != other.device_gcode_transformations) result.emplace_back("device G-code transformations");
    return result;
}

PrintFarmCompatibilityResult check_print_farm_compatibility(
    const PrintFarmFingerprint& sliced_job,
    const PrintFarmTarget& target)
{
    PrintFarmCompatibilityResult result;

    if (!target.has_validated_send_adapter) {
        result.status = PrintFarmCompatibility::Unsupported;
        result.explanation = "No validated print-send adapter is available for this printer.";
        return result;
    }
    if (!target.online) {
        result.status = PrintFarmCompatibility::Offline;
        result.explanation = "The printer is offline.";
        return result;
    }
    if (target.busy) {
        result.status = PrintFarmCompatibility::Busy;
        result.explanation = "The printer is already busy.";
        return result;
    }
    if (!sliced_job.is_complete() || !target.fingerprint.is_complete()) {
        result.status = PrintFarmCompatibility::MissingInformation;
        result.explanation = "Required printer or sliced-job compatibility information is missing.";
        return result;
    }

    result.differences = sliced_job.differences(target.fingerprint);
    if (!result.differences.empty()) {
        result.status = PrintFarmCompatibility::NeedsSeparateSlice;
        result.explanation = "This printer's execution settings differ from the sliced job.";
        return result;
    }

    result.status = PrintFarmCompatibility::Compatible;
    result.explanation = "The printer matches the sliced job's execution fingerprint.";
    return result;
}

} // namespace GUI
} // namespace Slic3r
