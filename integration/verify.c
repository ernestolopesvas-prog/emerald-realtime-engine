#include <mgba/flags.h>
#include <mgba/core/core.h>
#include <mgba/gba/core.h>
#include <stdio.h>

int main(int argc, char **argv)
{
    struct mCore *core = GBACoreCreate();
    if (argc != 2 || !core || !core->init(core)) return 1;
    mCoreInitConfig(core, NULL);
    if (!mCoreLoadFile(core, argv[1])) return 2;
    core->reset(core);
    unsigned report = 0;
    for (int i = 0; !report && i < 90; i++) {
        core->runFrame(core);
        report = core->busRead32(core, 0x02000000);
    }
    core->deinit(core);
    printf("probe=%04x\n", report);
    return report != 0x3300;
}
