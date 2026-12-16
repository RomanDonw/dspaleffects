/*
    This Source Code Form is subject to the terms of the Mozilla Public
    License, v. 2.0. If a copy of the MPL was not distributed with this
    file, You can obtain one at https://mozilla.org/MPL/2.0/.
*/

#include "base/base.h"

#include <stddef.h>
#include <stdio.h>
#include <stdbool.h>
#include <string.h>

const struct option effect_longopts[] =
{
    { .name = "delay", .has_arg = required_argument, .val = 256, .flag = NULL },
    { .name = "LRDelay", .has_arg = required_argument, .val = 257, .flag = NULL },
    { .name = "damping", .has_arg = required_argument, .val = 258, .flag = NULL },
    { .name = "feedback", .has_arg = required_argument, .val = 259, .flag = NULL },
    { .name = "spread", .has_arg = required_argument, .val = 260, .flag = NULL },
    {0}
};

#include "macro.h"
static floatopt floatopts[5] = {0};

DSPModuleReturnCode effect_optcallback(DSPLoaderAPILogFunctionPrototype log, int optid)
{
    switch (optid)
    {
        PARSELONGFLOATOPT(256, 0, "delay")
        PARSELONGFLOATOPT(257, 1, "LRDelay")
        PARSELONGFLOATOPT(258, 2, "damping")
        PARSELONGFLOATOPT(259, 3, "feedback")
        PARSELONGFLOATOPT(260, 4, "spread")
    }
    return DSPModuleReturnCode_Continue;
}

DSPModuleReturnCode effect_poststartup(DSPLoaderAPILogFunctionPrototype log, const struct json_object *configroot, bool strongconfoptcheck, ALuint effect, const char **sysname, const char **dispname)
{
    alEffecti(effect, AL_EFFECT_TYPE, AL_EFFECT_ECHO);

    if (configroot)
    {
        struct json_object *jobj;
        float f;

        GETFLTCONFOPTHELPER(0, "delay", AL_ECHO_DELAY);
        GETFLTCONFOPTHELPER(1, "LRDelay", AL_ECHO_LRDELAY);
        GETFLTCONFOPTHELPER(2, "damping", AL_ECHO_DAMPING);
        GETFLTCONFOPTHELPER(3, "feedback", AL_ECHO_FEEDBACK);
        GETFLTCONFOPTHELPER(4, "spread", AL_ECHO_SPREAD);
    }

    SETEFFFLOATPROPFROMOPT(0, AL_ECHO_DELAY);
    SETEFFFLOATPROPFROMOPT(1, AL_ECHO_LRDELAY);
    SETEFFFLOATPROPFROMOPT(2, AL_ECHO_DAMPING);
    SETEFFFLOATPROPFROMOPT(3, AL_ECHO_FEEDBACK);
    SETEFFFLOATPROPFROMOPT(4, AL_ECHO_SPREAD);

    *sysname = "OALechoEffect";
    *dispname = "OpenAL Echo Effect";
    return DSPModuleReturnCode_Continue;
}

void effect_printprops(DSPLoaderAPILogFunctionPrototype log, ALuint effect)
{
    float f;
    alGetEffectf(effect, AL_ECHO_DELAY, &f); log(DSPLogLevel_Info, "  delay: %f", f);
    alGetEffectf(effect, AL_ECHO_LRDELAY, &f); log(DSPLogLevel_Info, "  LRDelay: %f", f);
    alGetEffectf(effect, AL_ECHO_DAMPING, &f); log(DSPLogLevel_Info, "  damping: %f", f);
    alGetEffectf(effect, AL_ECHO_FEEDBACK, &f); log(DSPLogLevel_Info, "  feedback: %f", f);
    alGetEffectf(effect, AL_ECHO_SPREAD, &f); log(DSPLogLevel_Info, "  spread: %f", f);
}