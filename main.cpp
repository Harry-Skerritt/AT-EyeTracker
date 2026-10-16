#include <iostream>
#include <eyeware/beam_eye_tracker.h>

int main() {
    std::cout << "Beam Eye Tracking SDK Test" << std::endl;

    const eyeware::beam_eye_tracker::API api(
        "MyImmersiveGame",
        {1, 1, 1, 1}
    );

    eyeware::beam_eye_tracker::Version ver = api.get_version();
    printf("SDK Version: %d.%d.%d.%d\n",
        ver.major, ver.minor, ver.patch, ver.build);

    return 0;
}