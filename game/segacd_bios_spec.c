/* Title identities and BIOS binding hooks; no firmware bytes. */
#include "app_title.h"
#include "program_inputs.h"
#include "segacd_bios.h"
static int accept_bios(const uint8_t *bytes,size_t size)
{return size==131072u&&segacd_program_image_matches(bytes,size,"807384678ef259494d943eddb6954dfc7069693d0dde0c424e2028488d88e81a");}
static int bind_inputs(const uint8_t *bytes,size_t size,SegaCDImage *image)
{(void)image;return accept_bios(bytes,size)&&segacd_bios_bind_image(bytes,size);}
static const SegaCDNativeProgram *program(void)
{
    static const M68kStepModule *const main_modules[]={&segacd_bios_module};
    static const SegaCDNativeProgram value={main_modules,NULL,1,0,NULL};
    return &value;
}
const SegaCDAppTitle segacd_app_title={
    "Sega CD BIOS","v0.1.0","segacd_bios.brm","segacd_bios-settings.ini","boxart.png",320,0,
    program,bind_inputs,accept_bios,NULL,NULL,NULL,NULL,NULL,NULL,NULL,NULL
};
