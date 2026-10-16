#include <iostream>
#include <eyeware/beam_eye_tracker.h>

int main() {
    std::unique_ptr<eyeware::beam_eye_tracker::API> api;

    try {
        api = std::make_unique<eyeware::beam_eye_tracker::API>(
            "MyImmersiveGame",
            (eyeware::beam_eye_tracker::ViewportGeometry){1, 1, 1, 1}
        );
    } catch (const std::exception& e) {
        std::cerr << "SDK Init failed: " << e.what() << std::endl;
        return 1;
    }

    auto ver = api->get_version();
    printf("SDK Version: %d.%d.%d.%d\n",
        ver.major, ver.minor, ver.patch, ver.build);

    api->attempt_starting_the_beam_eye_tracker();

    return 0;
}