/* Title identities and the BIOS native program; no firmware bytes. */
#include "app_title.h"
#include "program_inputs.h"
extern const RecompModule *const segacd_native_main_modules[];
extern const unsigned segacd_native_main_count;
static int accept_bios(const uint8_t *bytes,size_t size)
{return size==131072u&&segacd_program_image_matches(bytes,size,"807384678ef259494d943eddb6954dfc7069693d0dde0c424e2028488d88e81a");}
static int bind_inputs(const uint8_t *bytes,size_t size,SegaCDImage *image)
{(void)image;return accept_bios(bytes,size);}
static const SegaCDNativeProgram *program(void)
{
    /* The generated BIOS module; its functions run once their bytes are
     * proven against the loaded BIOS. RAM-loaded code uses the counted floor. */
    static SegaCDNativeProgram value;
    value=(SegaCDNativeProgram){segacd_native_main_modules,NULL,segacd_native_main_count,0,NULL};
    return &value;
}
const SegaCDAppTitle segacd_app_title={
    "Sega CD BIOS","v0.1.0","segacd_bios.brm","segacd_bios-settings.ini","boxart.png",320,0,
    program,bind_inputs,accept_bios,NULL,NULL,NULL,NULL,NULL,NULL,NULL,NULL
};
