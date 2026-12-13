#include <mgba/flags.h>
#include <mgba/core/core.h>
#include <mgba/gba/core.h>
#include <stdio.h>

int main(int argc, char **argv)
{
    const unsigned inputs[] = {0, 16, 0};
    struct mCore *core = GBACoreCreate();
    if (argc != 2 || !core || !core->init(core))
        return 1;
    mCoreInitConfig(core, NULL);
    if (!mCoreLoadFile(core, argv[1]))
        return 2;
    core->reset(core);
    int failed = 0;
    for (unsigned i = 0; i < 3; ++i) {
        core->setKeys(core, inputs[i]);
        for (int j = 0; j < 5; ++j)
            core->runFrame(core);
        unsigned value = core->busRead16(core, 0x02000000) & 0x3ff;
        printf("keys=%03x EWRAM=%03x\n", inputs[i], value);
        failed |= value != (0x3ff ^ inputs[i]);
    }
    core->deinit(core);
    return failed;
}
