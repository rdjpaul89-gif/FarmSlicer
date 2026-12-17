#include <catch2/catch_test_macros.hpp>
#include "slic3r/GUI/PrintFarmManager.hpp"

using namespace Slic3r::GUI;

namespace {
PrintFarmFingerprint complete_fingerprint()
{
    PrintFarmFingerprint value;
    value.printer_model = "bambu-x1c";
    value.firmware_capabilities = "lan-gcode-v1";
    value.build_volume_x = 256;
    value.build_volume_y = 256;
    value.build_volume_z = 256;
    value.coordinate_system = "cartesian-origin-front-left";
    value.nozzle_configuration = "0.4mm-single";
    value.filament_and_material = "PLA-1.75";
    value.build_plate = "textured-pei";
    value.process_profile = "profile-hash-123";
    value.machine_start_gcode = "start-hash";
    value.machine_end_gcode = "end-hash";
    value.tool_and_extruder_mapping = "tool-map-0";
    value.device_gcode_transformations = "none";
    return value;
}

PrintFarmTarget matching_target()
{
    PrintFarmTarget target;
    target.device_id = "printer-1";
    target.online = true;
    target.has_validated_send_adapter = true;
    target.fingerprint = complete_fingerprint();
    return target;
}
}

TEST_CASE("Print farm permits a target only when the complete execution fingerprint matches")
{
    const auto job = complete_fingerprint();
    const auto result = check_print_farm_compatibility(job, matching_target());
    REQUIRE(result.status == PrintFarmCompatibility::Compatible);
    REQUIRE(result.differences.empty());
}

TEST_CASE("Print farm reports each material execution mismatch")
{
    const auto job = complete_fingerprint();
    auto target = matching_target();
    target.fingerprint.nozzle_configuration = "0.6mm-single";
    target.fingerprint.machine_start_gcode = "different-start-hash";

    const auto result = check_print_farm_compatibility(job, target);
    REQUIRE(result.status == PrintFarmCompatibility::NeedsSeparateSlice);
    REQUIRE(result.differences.size() == 2);
}

TEST_CASE("Print farm fails closed when required compatibility data is missing")
{
    auto target = matching_target();
    target.fingerprint.firmware_capabilities.clear();

    const auto result = check_print_farm_compatibility(complete_fingerprint(), target);
    REQUIRE(result.status == PrintFarmCompatibility::MissingInformation);
}

TEST_CASE("Print farm does not treat offline, busy or unsupported printers as compatible")
{
    const auto job = complete_fingerprint();
    auto target = matching_target();

    target.online = false;
    REQUIRE(check_print_farm_compatibility(job, target).status == PrintFarmCompatibility::Offline);

    target.online = true;
    target.busy = true;
    REQUIRE(check_print_farm_compatibility(job, target).status == PrintFarmCompatibility::Busy);

    target.busy = false;
    target.has_validated_send_adapter = false;
    REQUIRE(check_print_farm_compatibility(job, target).status == PrintFarmCompatibility::Unsupported);
}
