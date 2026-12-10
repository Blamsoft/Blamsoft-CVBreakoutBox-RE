// CV Breakout Box Main
// Copyright 2013 Blamsoft, Inc.
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "Jukebox.h"
#include "debug.h"
#include "properties.h"
#include "outputs.h"
#include "dsp.h"

enum tagIndex {
    // custom_properties
    instance,
    led_gate_in_1,
    led_gate_in_2,
    led_gate_in_3,
    led_gate_in_4,
    led_gate_in_5,
    led_gate_in_6,
    led_gate_in_7,
    led_gate_in_8,
    led_gate_out_1,
    led_gate_out_2,
    led_gate_out_3,
    led_gate_out_4,
    led_gate_out_5,
    led_gate_out_6,
    led_gate_out_7,
    led_gate_out_8,
    sizeofTags,
};

static void CreateTagTable(int *tags) {
    // Custom Properties
    TJBox_ObjectRef customPropertiesRef = JBox_GetMotherboardObjectRef("/custom_properties");
    // Instance
    TJBox_PropertyRef propertyRef = JBox_MakePropertyRef(customPropertiesRef, "instance");
    TJBox_Tag propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[instance] = (int)propertyTag;
    // LED Gate Input 1
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "led_gate_in_1");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[led_gate_in_1] = (int)propertyTag;
    // LED Gate Input 2
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "led_gate_in_2");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[led_gate_in_2] = (int)propertyTag;
    // LED Gate Input 3
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "led_gate_in_3");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[led_gate_in_3] = (int)propertyTag;
    // LED Gate Input 4
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "led_gate_in_4");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[led_gate_in_4] = (int)propertyTag;
    // LED Gate Input 5
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "led_gate_in_5");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[led_gate_in_5] = (int)propertyTag;
    // LED Gate Input 6
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "led_gate_in_6");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[led_gate_in_6] = (int)propertyTag;
    // LED Gate Input 7
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "led_gate_in_7");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[led_gate_in_7] = (int)propertyTag;
    // LED Gate Input 8
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "led_gate_in_8");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[led_gate_in_8] = (int)propertyTag;
    // LED Gate Output 1
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "led_gate_out_1");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[led_gate_out_1] = (int)propertyTag;
    // LED Gate Output 2
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "led_gate_out_2");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[led_gate_out_2] = (int)propertyTag;
    // LED Gate Output 3
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "led_gate_out_3");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[led_gate_out_3] = (int)propertyTag;
    // LED Gate Output 4
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "led_gate_out_4");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[led_gate_out_4] = (int)propertyTag;
    // LED Gate Output 5
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "led_gate_out_5");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[led_gate_out_5] = (int)propertyTag;
    // LED Gate Output 6
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "led_gate_out_6");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[led_gate_out_6] = (int)propertyTag;
    // LED Gate Output 7
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "led_gate_out_7");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[led_gate_out_7] = (int)propertyTag;
    // LED Gate Output 8
    propertyRef = JBox_MakePropertyRef(customPropertiesRef, "led_gate_out_8");
    propertyTag = JBox_GetPropertyTag(propertyRef);
    tags[led_gate_out_8] = (int)propertyTag;
}

typedef struct buffers {
    // buffers
} buffers_t;

typedef struct instance {
    int tags[sizeofTags];
    data_t *data_cur;
    data_t *data_prev;
    outputs_t *outputs_cur;
    outputs_t *outputs_prev;
    buffers_t *buffers;
    dsp_t *dsp_cur;
    dsp_t *dsp_prev;
    bool crossfade;
    double crossfade_counter;
    double crossfade_increment;
} instance_t;

void *JBox_Export_CreateNativeObject(const char iOperation[], const TJBox_Value iParams[], TJBox_UInt32 iParamCount) {
    if (iParams) {} // unused
    SetupDebug();
    WriteDebug("CreateNativeObject: %s\n", iOperation);
    instance_t *myInstance = NULL;
    if (*iOperation == 'I' && iParamCount == 0) {
        // instance
        myInstance = new instance_t;
        CreateTagTable(myInstance->tags);
        myInstance->data_cur = new data_t();
        myInstance->data_prev = new data_t();
        myInstance->outputs_cur = new outputs_t();
        myInstance->outputs_prev = new outputs_t();
        myInstance->buffers = new buffers_t;
        #if BLAM_MALLOC
        int alignment = JBox_GetMemoryAlignment();
        #endif
        myInstance->dsp_cur = new dsp_t(myInstance->data_cur, myInstance->outputs_cur);
        myInstance->dsp_prev = new dsp_t(myInstance->data_prev, myInstance->outputs_prev);
        myInstance->crossfade = false;
        WriteDebug("Created instance! myInstance @ %x\n", myInstance);
    }
    else {
        WriteDebug("CreateNativeObject: iOperation = %s, iParamCount = %d\n", iOperation, iParamCount);
    }
    return myInstance;
}

const char *const bool_names[] = {
    "False",
    "True",
};

void JBox_Export_RenderRealtime(void *iInstanceData, const TJBox_PropertyDiff iPropertyDiffs[], TJBox_UInt32 iDiffCount) {
    // receive the instance struct
    instance_t *myInstance = (instance_t*)iInstanceData;
    if (!myInstance) {
        WriteDebug("myInstance @ NULL\n");
        return;
    }
    data_t *curData = myInstance->data_cur;
    data_t *prevData = myInstance->data_prev;
    outputs_t *curOutputs = myInstance->outputs_cur;
    outputs_t *prevOutputs = myInstance->outputs_prev;
    dsp_t *curDSP = myInstance->dsp_cur;
    dsp_t *prevDSP = myInstance->dsp_prev;
    // process incoming property changes
    if (iDiffCount > 0) {
        for (int i = 0; i < (int)iDiffCount; i++) {
            // update note states
            if (iPropertyDiffs[i].fPropertyRef.fObject == JBox_GetMotherboardObjectRef("/note_states")) {
                continue;
            }
            // update curData
            if (myInstance->tags[instance] == (int)iPropertyDiffs[i].fPropertyTag) {
                WriteDebug("Instance! myInstance @ %x\n", myInstance);
            }
            else if (kJBox_EnvironmentMasterTune == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value master_tune = iPropertyDiffs[i].fCurrentValue;
                curData->master_tune = (int)JBox_GetNumber(master_tune);
                curData->master_tune_value = 440*(double)pow(2, curData->master_tune/1200.0);
                WriteDebug("Master Tune Value: %f\n", curData->master_tune_value);
            }
            else if (kJBox_EnvironmentSystemSampleRate == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value system_sample_rate = iPropertyDiffs[i].fCurrentValue;
                curData->system_sample_rate = (int)JBox_GetNumber(system_sample_rate);
                WriteDebug("System Sample Rate: %d\n", curData->system_sample_rate);
            }
            else if (kJBox_EnvironmentInstanceID == (int)iPropertyDiffs[i].fPropertyTag) {
                WriteDebug("Instance ID!\n");
            }
            else if (kJBox_TransportPlayPos == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value value = iPropertyDiffs[i].fCurrentValue;
                double play_pos = (double)JBox_GetNumber(value);
                curDSP->transport(play_pos);
            }
            else if (kJBox_TransportTempo == (int)iPropertyDiffs[i].fPropertyTag) {
                TJBox_Value tempo = iPropertyDiffs[i].fCurrentValue;
                curData->tempo = (double)JBox_GetNumber(tempo);
                WriteDebug("Tempo: %f\n", curData->tempo);
            }
            else if (kJBox_TransportRequestResetAudio == (int)iPropertyDiffs[i].fPropertyTag) {
                curDSP->reset();
            }
            else if (myInstance->tags[led_gate_in_1] == (int)iPropertyDiffs[i].fPropertyTag) {
                // ignore
            }
            else if (myInstance->tags[led_gate_in_2] == (int)iPropertyDiffs[i].fPropertyTag) {
                // ignore
            }
            else if (myInstance->tags[led_gate_in_3] == (int)iPropertyDiffs[i].fPropertyTag) {
                // ignore
            }
            else if (myInstance->tags[led_gate_in_4] == (int)iPropertyDiffs[i].fPropertyTag) {
                // ignore
            }
            else if (myInstance->tags[led_gate_in_5] == (int)iPropertyDiffs[i].fPropertyTag) {
                // ignore
            }
            else if (myInstance->tags[led_gate_in_6] == (int)iPropertyDiffs[i].fPropertyTag) {
                // ignore
            }
            else if (myInstance->tags[led_gate_in_7] == (int)iPropertyDiffs[i].fPropertyTag) {
                // ignore
            }
            else if (myInstance->tags[led_gate_in_8] == (int)iPropertyDiffs[i].fPropertyTag) {
                // ignore
            }
            else if (myInstance->tags[led_gate_out_1] == (int)iPropertyDiffs[i].fPropertyTag) {
                // ignore
            }
            else if (myInstance->tags[led_gate_out_2] == (int)iPropertyDiffs[i].fPropertyTag) {
                // ignore
            }
            else if (myInstance->tags[led_gate_out_3] == (int)iPropertyDiffs[i].fPropertyTag) {
                // ignore
            }
            else if (myInstance->tags[led_gate_out_4] == (int)iPropertyDiffs[i].fPropertyTag) {
                // ignore
            }
            else if (myInstance->tags[led_gate_out_5] == (int)iPropertyDiffs[i].fPropertyTag) {
                // ignore
            }
            else if (myInstance->tags[led_gate_out_6] == (int)iPropertyDiffs[i].fPropertyTag) {
                // ignore
            }
            else if (myInstance->tags[led_gate_out_7] == (int)iPropertyDiffs[i].fPropertyTag) {
                // ignore
            }
            else if (myInstance->tags[led_gate_out_8] == (int)iPropertyDiffs[i].fPropertyTag) {
                // ignore
            }
            else if (kJBox_CVInputValue == iPropertyDiffs[i].fPropertyTag) {
                TJBox_ObjectRef objectRef;
                TJBox_PropertyRef propertyRef;
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_gate_1");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_gate_1_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_gate_1_value = (double)JBox_GetNumber(cv_in_gate_1_value);
                    if (curData->cv_in_gate_1_value > 1.0) curData->cv_in_gate_1_value = 1.0;
                    if (curData->cv_in_gate_1_value < -1.0) curData->cv_in_gate_1_value = -1.0;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_gate_2");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_gate_2_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_gate_2_value = (double)JBox_GetNumber(cv_in_gate_2_value);
                    if (curData->cv_in_gate_2_value > 1.0) curData->cv_in_gate_2_value = 1.0;
                    if (curData->cv_in_gate_2_value < -1.0) curData->cv_in_gate_2_value = -1.0;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_gate_3");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_gate_3_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_gate_3_value = (double)JBox_GetNumber(cv_in_gate_3_value);
                    if (curData->cv_in_gate_3_value > 1.0) curData->cv_in_gate_3_value = 1.0;
                    if (curData->cv_in_gate_3_value < -1.0) curData->cv_in_gate_3_value = -1.0;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_gate_4");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_gate_4_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_gate_4_value = (double)JBox_GetNumber(cv_in_gate_4_value);
                    if (curData->cv_in_gate_4_value > 1.0) curData->cv_in_gate_4_value = 1.0;
                    if (curData->cv_in_gate_4_value < -1.0) curData->cv_in_gate_4_value = -1.0;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_gate_5");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_gate_5_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_gate_5_value = (double)JBox_GetNumber(cv_in_gate_5_value);
                    if (curData->cv_in_gate_5_value > 1.0) curData->cv_in_gate_5_value = 1.0;
                    if (curData->cv_in_gate_5_value < -1.0) curData->cv_in_gate_5_value = -1.0;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_gate_6");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_gate_6_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_gate_6_value = (double)JBox_GetNumber(cv_in_gate_6_value);
                    if (curData->cv_in_gate_6_value > 1.0) curData->cv_in_gate_6_value = 1.0;
                    if (curData->cv_in_gate_6_value < -1.0) curData->cv_in_gate_6_value = -1.0;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_gate_7");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_gate_7_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_gate_7_value = (double)JBox_GetNumber(cv_in_gate_7_value);
                    if (curData->cv_in_gate_7_value > 1.0) curData->cv_in_gate_7_value = 1.0;
                    if (curData->cv_in_gate_7_value < -1.0) curData->cv_in_gate_7_value = -1.0;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_gate_8");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_gate_8_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_gate_8_value = (double)JBox_GetNumber(cv_in_gate_8_value);
                    if (curData->cv_in_gate_8_value > 1.0) curData->cv_in_gate_8_value = 1.0;
                    if (curData->cv_in_gate_8_value < -1.0) curData->cv_in_gate_8_value = -1.0;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_note_1");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_note_1_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_note_1_value = (double)JBox_GetNumber(cv_in_note_1_value);
                    if (curData->cv_in_note_1_value > 1.0) curData->cv_in_note_1_value = 1.0;
                    if (curData->cv_in_note_1_value < -1.0) curData->cv_in_note_1_value = -1.0;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_note_2");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_note_2_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_note_2_value = (double)JBox_GetNumber(cv_in_note_2_value);
                    if (curData->cv_in_note_2_value > 1.0) curData->cv_in_note_2_value = 1.0;
                    if (curData->cv_in_note_2_value < -1.0) curData->cv_in_note_2_value = -1.0;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_note_3");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_note_3_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_note_3_value = (double)JBox_GetNumber(cv_in_note_3_value);
                    if (curData->cv_in_note_3_value > 1.0) curData->cv_in_note_3_value = 1.0;
                    if (curData->cv_in_note_3_value < -1.0) curData->cv_in_note_3_value = -1.0;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_note_4");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_note_4_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_note_4_value = (double)JBox_GetNumber(cv_in_note_4_value);
                    if (curData->cv_in_note_4_value > 1.0) curData->cv_in_note_4_value = 1.0;
                    if (curData->cv_in_note_4_value < -1.0) curData->cv_in_note_4_value = -1.0;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_note_5");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_note_5_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_note_5_value = (double)JBox_GetNumber(cv_in_note_5_value);
                    if (curData->cv_in_note_5_value > 1.0) curData->cv_in_note_5_value = 1.0;
                    if (curData->cv_in_note_5_value < -1.0) curData->cv_in_note_5_value = -1.0;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_note_6");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_note_6_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_note_6_value = (double)JBox_GetNumber(cv_in_note_6_value);
                    if (curData->cv_in_note_6_value > 1.0) curData->cv_in_note_6_value = 1.0;
                    if (curData->cv_in_note_6_value < -1.0) curData->cv_in_note_6_value = -1.0;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_note_7");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_note_7_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_note_7_value = (double)JBox_GetNumber(cv_in_note_7_value);
                    if (curData->cv_in_note_7_value > 1.0) curData->cv_in_note_7_value = 1.0;
                    if (curData->cv_in_note_7_value < -1.0) curData->cv_in_note_7_value = -1.0;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_note_8");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_note_8_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_note_8_value = (double)JBox_GetNumber(cv_in_note_8_value);
                    if (curData->cv_in_note_8_value > 1.0) curData->cv_in_note_8_value = 1.0;
                    if (curData->cv_in_note_8_value < -1.0) curData->cv_in_note_8_value = -1.0;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_polygate");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_polygate_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_polygate_value = (double)JBox_GetNumber(cv_in_polygate_value);
                    if (curData->cv_in_polygate_value > 1.0) curData->cv_in_polygate_value = 1.0;
                    if (curData->cv_in_polygate_value < -1.0) curData->cv_in_polygate_value = -1.0;
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_polynote");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_polynote_value = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_polynote_value = (double)JBox_GetNumber(cv_in_polynote_value);
                    if (curData->cv_in_polynote_value > 1.0) curData->cv_in_polynote_value = 1.0;
                    if (curData->cv_in_polynote_value < -1.0) curData->cv_in_polynote_value = -1.0;
                    continue;
                }
                WriteDebug("Error: Tag %d, Key %s\n", iPropertyDiffs[i].fPropertyTag, iPropertyDiffs[i].fPropertyRef.fKey);
            }
            else if (kJBox_CVInputConnected == iPropertyDiffs[i].fPropertyTag) {
                TJBox_ObjectRef objectRef;
                TJBox_PropertyRef propertyRef;
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_gate_1");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_gate_1_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_gate_1_connected = JBox_GetBoolean(cv_in_gate_1_connected) != 0;
                    WriteDebug("CV Input Gate 1 Connected: %s\n", bool_names[curData->cv_in_gate_1_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_gate_2");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_gate_2_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_gate_2_connected = JBox_GetBoolean(cv_in_gate_2_connected) != 0;
                    WriteDebug("CV Input Gate 2 Connected: %s\n", bool_names[curData->cv_in_gate_2_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_gate_3");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_gate_3_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_gate_3_connected = JBox_GetBoolean(cv_in_gate_3_connected) != 0;
                    WriteDebug("CV Input Gate 3 Connected: %s\n", bool_names[curData->cv_in_gate_3_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_gate_4");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_gate_4_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_gate_4_connected = JBox_GetBoolean(cv_in_gate_4_connected) != 0;
                    WriteDebug("CV Input Gate 4 Connected: %s\n", bool_names[curData->cv_in_gate_4_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_gate_5");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_gate_5_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_gate_5_connected = JBox_GetBoolean(cv_in_gate_5_connected) != 0;
                    WriteDebug("CV Input Gate 5 Connected: %s\n", bool_names[curData->cv_in_gate_5_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_gate_6");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_gate_6_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_gate_6_connected = JBox_GetBoolean(cv_in_gate_6_connected) != 0;
                    WriteDebug("CV Input Gate 6 Connected: %s\n", bool_names[curData->cv_in_gate_6_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_gate_7");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_gate_7_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_gate_7_connected = JBox_GetBoolean(cv_in_gate_7_connected) != 0;
                    WriteDebug("CV Input Gate 7 Connected: %s\n", bool_names[curData->cv_in_gate_7_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_gate_8");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_gate_8_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_gate_8_connected = JBox_GetBoolean(cv_in_gate_8_connected) != 0;
                    WriteDebug("CV Input Gate 8 Connected: %s\n", bool_names[curData->cv_in_gate_8_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_note_1");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_note_1_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_note_1_connected = JBox_GetBoolean(cv_in_note_1_connected) != 0;
                    WriteDebug("CV Input Note 1 Connected: %s\n", bool_names[curData->cv_in_note_1_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_note_2");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_note_2_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_note_2_connected = JBox_GetBoolean(cv_in_note_2_connected) != 0;
                    WriteDebug("CV Input Note 2 Connected: %s\n", bool_names[curData->cv_in_note_2_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_note_3");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_note_3_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_note_3_connected = JBox_GetBoolean(cv_in_note_3_connected) != 0;
                    WriteDebug("CV Input Note 3 Connected: %s\n", bool_names[curData->cv_in_note_3_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_note_4");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_note_4_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_note_4_connected = JBox_GetBoolean(cv_in_note_4_connected) != 0;
                    WriteDebug("CV Input Note 4 Connected: %s\n", bool_names[curData->cv_in_note_4_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_note_5");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_note_5_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_note_5_connected = JBox_GetBoolean(cv_in_note_5_connected) != 0;
                    WriteDebug("CV Input Note 5 Connected: %s\n", bool_names[curData->cv_in_note_5_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_note_6");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_note_6_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_note_6_connected = JBox_GetBoolean(cv_in_note_6_connected) != 0;
                    WriteDebug("CV Input Note 6 Connected: %s\n", bool_names[curData->cv_in_note_6_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_note_7");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_note_7_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_note_7_connected = JBox_GetBoolean(cv_in_note_7_connected) != 0;
                    WriteDebug("CV Input Note 7 Connected: %s\n", bool_names[curData->cv_in_note_7_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_note_8");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_note_8_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_note_8_connected = JBox_GetBoolean(cv_in_note_8_connected) != 0;
                    WriteDebug("CV Input Note 8 Connected: %s\n", bool_names[curData->cv_in_note_8_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_polygate");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_polygate_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_polygate_connected = JBox_GetBoolean(cv_in_polygate_connected) != 0;
                    WriteDebug("CV Input Polygate Connected: %s\n", bool_names[curData->cv_in_polygate_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_inputs/cv_in_polynote");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_in_polynote_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_in_polynote_connected = JBox_GetBoolean(cv_in_polynote_connected) != 0;
                    WriteDebug("CV Input Polynote Connected: %s\n", bool_names[curData->cv_in_polynote_connected]);
                    continue;
                }
                WriteDebug("Error: Tag %d, Key %s\n", iPropertyDiffs[i].fPropertyTag, iPropertyDiffs[i].fPropertyRef.fKey);
            }
            else if (kJBox_CVOutputValue == iPropertyDiffs[i].fPropertyTag) {
                TJBox_ObjectRef objectRef;
                TJBox_PropertyRef propertyRef;
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_polygate");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Polygate Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_polynote");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Polynote Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_gate_1");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Gate 1 Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_gate_2");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Gate 2 Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_gate_3");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Gate 3 Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_gate_4");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Gate 4 Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_gate_5");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Gate 5 Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_gate_6");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Gate 6 Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_gate_7");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Gate 7 Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_gate_8");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Gate 8 Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_note_1");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Note 1 Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_note_2");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Note 2 Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_note_3");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Note 3 Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_note_4");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Note 4 Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_note_5");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Note 5 Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_note_6");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Note 6 Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_note_7");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Note 7 Value!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_note_8");
                propertyRef = JBox_MakePropertyRef(objectRef, "value");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Note 8 Value!\n");
                    continue;
                }
                WriteDebug("Error: Tag %d, Key %s\n", iPropertyDiffs[i].fPropertyTag, iPropertyDiffs[i].fPropertyRef.fKey);
            }
            else if (kJBox_CVOutputConnected == iPropertyDiffs[i].fPropertyTag) {
                TJBox_ObjectRef objectRef;
                TJBox_PropertyRef propertyRef;
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_polygate");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_polygate_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_polygate_connected = JBox_GetBoolean(cv_out_polygate_connected) != 0;
                    WriteDebug("CV Output Polygate Connected: %s\n", bool_names[curData->cv_out_polygate_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_polynote");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_polynote_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_polynote_connected = JBox_GetBoolean(cv_out_polynote_connected) != 0;
                    WriteDebug("CV Output Polynote Connected: %s\n", bool_names[curData->cv_out_polynote_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_gate_1");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_gate_1_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_gate_1_connected = JBox_GetBoolean(cv_out_gate_1_connected) != 0;
                    WriteDebug("CV Output Gate 1 Connected: %s\n", bool_names[curData->cv_out_gate_1_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_gate_2");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_gate_2_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_gate_2_connected = JBox_GetBoolean(cv_out_gate_2_connected) != 0;
                    WriteDebug("CV Output Gate 2 Connected: %s\n", bool_names[curData->cv_out_gate_2_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_gate_3");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_gate_3_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_gate_3_connected = JBox_GetBoolean(cv_out_gate_3_connected) != 0;
                    WriteDebug("CV Output Gate 3 Connected: %s\n", bool_names[curData->cv_out_gate_3_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_gate_4");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_gate_4_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_gate_4_connected = JBox_GetBoolean(cv_out_gate_4_connected) != 0;
                    WriteDebug("CV Output Gate 4 Connected: %s\n", bool_names[curData->cv_out_gate_4_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_gate_5");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_gate_5_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_gate_5_connected = JBox_GetBoolean(cv_out_gate_5_connected) != 0;
                    WriteDebug("CV Output Gate 5 Connected: %s\n", bool_names[curData->cv_out_gate_5_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_gate_6");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_gate_6_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_gate_6_connected = JBox_GetBoolean(cv_out_gate_6_connected) != 0;
                    WriteDebug("CV Output Gate 6 Connected: %s\n", bool_names[curData->cv_out_gate_6_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_gate_7");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_gate_7_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_gate_7_connected = JBox_GetBoolean(cv_out_gate_7_connected) != 0;
                    WriteDebug("CV Output Gate 7 Connected: %s\n", bool_names[curData->cv_out_gate_7_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_gate_8");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_gate_8_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_gate_8_connected = JBox_GetBoolean(cv_out_gate_8_connected) != 0;
                    WriteDebug("CV Output Gate 8 Connected: %s\n", bool_names[curData->cv_out_gate_8_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_note_1");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_note_1_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_note_1_connected = JBox_GetBoolean(cv_out_note_1_connected) != 0;
                    WriteDebug("CV Output Note 1 Connected: %s\n", bool_names[curData->cv_out_note_1_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_note_2");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_note_2_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_note_2_connected = JBox_GetBoolean(cv_out_note_2_connected) != 0;
                    WriteDebug("CV Output Note 2 Connected: %s\n", bool_names[curData->cv_out_note_2_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_note_3");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_note_3_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_note_3_connected = JBox_GetBoolean(cv_out_note_3_connected) != 0;
                    WriteDebug("CV Output Note 3 Connected: %s\n", bool_names[curData->cv_out_note_3_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_note_4");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_note_4_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_note_4_connected = JBox_GetBoolean(cv_out_note_4_connected) != 0;
                    WriteDebug("CV Output Note 4 Connected: %s\n", bool_names[curData->cv_out_note_4_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_note_5");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_note_5_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_note_5_connected = JBox_GetBoolean(cv_out_note_5_connected) != 0;
                    WriteDebug("CV Output Note 5 Connected: %s\n", bool_names[curData->cv_out_note_5_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_note_6");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_note_6_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_note_6_connected = JBox_GetBoolean(cv_out_note_6_connected) != 0;
                    WriteDebug("CV Output Note 6 Connected: %s\n", bool_names[curData->cv_out_note_6_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_note_7");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_note_7_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_note_7_connected = JBox_GetBoolean(cv_out_note_7_connected) != 0;
                    WriteDebug("CV Output Note 7 Connected: %s\n", bool_names[curData->cv_out_note_7_connected]);
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_note_8");
                propertyRef = JBox_MakePropertyRef(objectRef, "connected");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    TJBox_Value cv_out_note_8_connected = iPropertyDiffs[i].fCurrentValue;
                    curData->cv_out_note_8_connected = JBox_GetBoolean(cv_out_note_8_connected) != 0;
                    WriteDebug("CV Output Note 8 Connected: %s\n", bool_names[curData->cv_out_note_8_connected]);
                    continue;
                }
                WriteDebug("Error: Tag %d, Key %s\n", iPropertyDiffs[i].fPropertyTag, iPropertyDiffs[i].fPropertyRef.fKey);
            }
            else if (kJBox_CVOutputDSPLatency == iPropertyDiffs[i].fPropertyTag) {
                TJBox_ObjectRef objectRef;
                TJBox_PropertyRef propertyRef;
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_polygate");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Polygate DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_polynote");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Polynote DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_gate_1");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Gate 1 DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_gate_2");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Gate 2 DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_gate_3");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Gate 3 DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_gate_4");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Gate 4 DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_gate_5");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Gate 5 DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_gate_6");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Gate 6 DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_gate_7");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Gate 7 DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_gate_8");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Gate 8 DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_note_1");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Note 1 DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_note_2");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Note 2 DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_note_3");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Note 3 DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_note_4");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Note 4 DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_note_5");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Note 5 DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_note_6");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Note 6 DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_note_7");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Note 7 DSP Latency!\n");
                    continue;
                }
                objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_note_8");
                propertyRef = JBox_MakePropertyRef(objectRef, "dsp_latency");
                if (JBox_IsReferencingSameProperty(propertyRef, iPropertyDiffs[i].fPropertyRef)) {
                    WriteDebug("CV Output Note 8 DSP Latency!\n");
                    continue;
                }
                WriteDebug("Error: Tag %d, Key %s\n", iPropertyDiffs[i].fPropertyTag, iPropertyDiffs[i].fPropertyRef.fKey);
            }
            else {
                WriteDebug("Error: Tag %d, Key %s\n", iPropertyDiffs[i].fPropertyTag, iPropertyDiffs[i].fPropertyRef.fKey);
            }
        }
    }
    // Apply CV In
    // Unfiltered Values
    // Get Buffer Data
    // DSP Processing
    curDSP->process(BATCH_SIZE);
    if (myInstance->crossfade) {
        // cross fade
        prevDSP->process(BATCH_SIZE);
        for (int i = 0; i < BATCH_SIZE; i++) {
            if (myInstance->crossfade_counter < curData->system_sample_rate) {
                myInstance->crossfade_counter += myInstance->crossfade_increment;
            }
        }
        if (myInstance->crossfade_counter >= curData->system_sample_rate) {
            myInstance->crossfade = false;
        }
    }
    // Silence Detection
    bool outDiff = false;
    // Write RT Owner
    if (curOutputs->led_gate_in_1 != prevOutputs->led_gate_in_1) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        if (curOutputs->led_gate_in_1 > 10) {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_gate_in_1], 10);
        }
        else if (curOutputs->led_gate_in_1 < 0) {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_gate_in_1], 0);
        }
        else {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_gate_in_1], curOutputs->led_gate_in_1);
        }
        outDiff = true;
    }
    if (curOutputs->led_gate_in_2 != prevOutputs->led_gate_in_2) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        if (curOutputs->led_gate_in_2 > 10) {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_gate_in_2], 10);
        }
        else if (curOutputs->led_gate_in_2 < 0) {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_gate_in_2], 0);
        }
        else {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_gate_in_2], curOutputs->led_gate_in_2);
        }
        outDiff = true;
    }
    if (curOutputs->led_gate_in_3 != prevOutputs->led_gate_in_3) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        if (curOutputs->led_gate_in_3 > 10) {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_gate_in_3], 10);
        }
        else if (curOutputs->led_gate_in_3 < 0) {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_gate_in_3], 0);
        }
        else {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_gate_in_3], curOutputs->led_gate_in_3);
        }
        outDiff = true;
    }
    if (curOutputs->led_gate_in_4 != prevOutputs->led_gate_in_4) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        if (curOutputs->led_gate_in_4 > 10) {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_gate_in_4], 10);
        }
        else if (curOutputs->led_gate_in_4 < 0) {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_gate_in_4], 0);
        }
        else {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_gate_in_4], curOutputs->led_gate_in_4);
        }
        outDiff = true;
    }
    if (curOutputs->led_gate_in_5 != prevOutputs->led_gate_in_5) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        if (curOutputs->led_gate_in_5 > 10) {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_gate_in_5], 10);
        }
        else if (curOutputs->led_gate_in_5 < 0) {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_gate_in_5], 0);
        }
        else {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_gate_in_5], curOutputs->led_gate_in_5);
        }
        outDiff = true;
    }
    if (curOutputs->led_gate_in_6 != prevOutputs->led_gate_in_6) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        if (curOutputs->led_gate_in_6 > 10) {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_gate_in_6], 10);
        }
        else if (curOutputs->led_gate_in_6 < 0) {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_gate_in_6], 0);
        }
        else {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_gate_in_6], curOutputs->led_gate_in_6);
        }
        outDiff = true;
    }
    if (curOutputs->led_gate_in_7 != prevOutputs->led_gate_in_7) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        if (curOutputs->led_gate_in_7 > 10) {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_gate_in_7], 10);
        }
        else if (curOutputs->led_gate_in_7 < 0) {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_gate_in_7], 0);
        }
        else {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_gate_in_7], curOutputs->led_gate_in_7);
        }
        outDiff = true;
    }
    if (curOutputs->led_gate_in_8 != prevOutputs->led_gate_in_8) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        if (curOutputs->led_gate_in_8 > 10) {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_gate_in_8], 10);
        }
        else if (curOutputs->led_gate_in_8 < 0) {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_gate_in_8], 0);
        }
        else {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_gate_in_8], curOutputs->led_gate_in_8);
        }
        outDiff = true;
    }
    if (curOutputs->led_gate_out_1 != prevOutputs->led_gate_out_1) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        if (curOutputs->led_gate_out_1 > 10) {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_gate_out_1], 10);
        }
        else if (curOutputs->led_gate_out_1 < 0) {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_gate_out_1], 0);
        }
        else {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_gate_out_1], curOutputs->led_gate_out_1);
        }
        outDiff = true;
    }
    if (curOutputs->led_gate_out_2 != prevOutputs->led_gate_out_2) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        if (curOutputs->led_gate_out_2 > 10) {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_gate_out_2], 10);
        }
        else if (curOutputs->led_gate_out_2 < 0) {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_gate_out_2], 0);
        }
        else {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_gate_out_2], curOutputs->led_gate_out_2);
        }
        outDiff = true;
    }
    if (curOutputs->led_gate_out_3 != prevOutputs->led_gate_out_3) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        if (curOutputs->led_gate_out_3 > 10) {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_gate_out_3], 10);
        }
        else if (curOutputs->led_gate_out_3 < 0) {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_gate_out_3], 0);
        }
        else {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_gate_out_3], curOutputs->led_gate_out_3);
        }
        outDiff = true;
    }
    if (curOutputs->led_gate_out_4 != prevOutputs->led_gate_out_4) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        if (curOutputs->led_gate_out_4 > 10) {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_gate_out_4], 10);
        }
        else if (curOutputs->led_gate_out_4 < 0) {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_gate_out_4], 0);
        }
        else {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_gate_out_4], curOutputs->led_gate_out_4);
        }
        outDiff = true;
    }
    if (curOutputs->led_gate_out_5 != prevOutputs->led_gate_out_5) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        if (curOutputs->led_gate_out_5 > 10) {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_gate_out_5], 10);
        }
        else if (curOutputs->led_gate_out_5 < 0) {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_gate_out_5], 0);
        }
        else {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_gate_out_5], curOutputs->led_gate_out_5);
        }
        outDiff = true;
    }
    if (curOutputs->led_gate_out_6 != prevOutputs->led_gate_out_6) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        if (curOutputs->led_gate_out_6 > 10) {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_gate_out_6], 10);
        }
        else if (curOutputs->led_gate_out_6 < 0) {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_gate_out_6], 0);
        }
        else {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_gate_out_6], curOutputs->led_gate_out_6);
        }
        outDiff = true;
    }
    if (curOutputs->led_gate_out_7 != prevOutputs->led_gate_out_7) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        if (curOutputs->led_gate_out_7 > 10) {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_gate_out_7], 10);
        }
        else if (curOutputs->led_gate_out_7 < 0) {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_gate_out_7], 0);
        }
        else {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_gate_out_7], curOutputs->led_gate_out_7);
        }
        outDiff = true;
    }
    if (curOutputs->led_gate_out_8 != prevOutputs->led_gate_out_8) {
        TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/custom_properties");
        if (curOutputs->led_gate_out_8 > 10) {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_gate_out_8], 10);
        }
        else if (curOutputs->led_gate_out_8 < 0) {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_gate_out_8], 0);
        }
        else {
            JBox_StoreMOMPropertyAsNumber(objectRef, (TJBox_Tag)myInstance->tags[led_gate_out_8], curOutputs->led_gate_out_8);
        }
        outDiff = true;
    }
    // Write CV Output
    if (curData->cv_out_polygate_connected) {
        if (curOutputs->cv_out_polygate != prevOutputs->cv_out_polygate) {
            TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_polygate");
            JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_polygate);
            outDiff = true;
        }
    }
    if (curData->cv_out_polynote_connected) {
        if (curOutputs->cv_out_polynote != prevOutputs->cv_out_polynote) {
            TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_polynote");
            JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_polynote);
            outDiff = true;
        }
    }
    if (curData->cv_out_gate_1_connected) {
        if (curOutputs->cv_out_gate_1 != prevOutputs->cv_out_gate_1) {
            TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_gate_1");
            JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_gate_1);
            outDiff = true;
        }
    }
    if (curData->cv_out_gate_2_connected) {
        if (curOutputs->cv_out_gate_2 != prevOutputs->cv_out_gate_2) {
            TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_gate_2");
            JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_gate_2);
            outDiff = true;
        }
    }
    if (curData->cv_out_gate_3_connected) {
        if (curOutputs->cv_out_gate_3 != prevOutputs->cv_out_gate_3) {
            TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_gate_3");
            JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_gate_3);
            outDiff = true;
        }
    }
    if (curData->cv_out_gate_4_connected) {
        if (curOutputs->cv_out_gate_4 != prevOutputs->cv_out_gate_4) {
            TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_gate_4");
            JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_gate_4);
            outDiff = true;
        }
    }
    if (curData->cv_out_gate_5_connected) {
        if (curOutputs->cv_out_gate_5 != prevOutputs->cv_out_gate_5) {
            TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_gate_5");
            JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_gate_5);
            outDiff = true;
        }
    }
    if (curData->cv_out_gate_6_connected) {
        if (curOutputs->cv_out_gate_6 != prevOutputs->cv_out_gate_6) {
            TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_gate_6");
            JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_gate_6);
            outDiff = true;
        }
    }
    if (curData->cv_out_gate_7_connected) {
        if (curOutputs->cv_out_gate_7 != prevOutputs->cv_out_gate_7) {
            TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_gate_7");
            JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_gate_7);
            outDiff = true;
        }
    }
    if (curData->cv_out_gate_8_connected) {
        if (curOutputs->cv_out_gate_8 != prevOutputs->cv_out_gate_8) {
            TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_gate_8");
            JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_gate_8);
            outDiff = true;
        }
    }
    if (curData->cv_out_note_1_connected) {
        if (curOutputs->cv_out_note_1 != prevOutputs->cv_out_note_1) {
            TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_note_1");
            JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_note_1);
            outDiff = true;
        }
    }
    if (curData->cv_out_note_2_connected) {
        if (curOutputs->cv_out_note_2 != prevOutputs->cv_out_note_2) {
            TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_note_2");
            JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_note_2);
            outDiff = true;
        }
    }
    if (curData->cv_out_note_3_connected) {
        if (curOutputs->cv_out_note_3 != prevOutputs->cv_out_note_3) {
            TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_note_3");
            JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_note_3);
            outDiff = true;
        }
    }
    if (curData->cv_out_note_4_connected) {
        if (curOutputs->cv_out_note_4 != prevOutputs->cv_out_note_4) {
            TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_note_4");
            JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_note_4);
            outDiff = true;
        }
    }
    if (curData->cv_out_note_5_connected) {
        if (curOutputs->cv_out_note_5 != prevOutputs->cv_out_note_5) {
            TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_note_5");
            JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_note_5);
            outDiff = true;
        }
    }
    if (curData->cv_out_note_6_connected) {
        if (curOutputs->cv_out_note_6 != prevOutputs->cv_out_note_6) {
            TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_note_6");
            JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_note_6);
            outDiff = true;
        }
    }
    if (curData->cv_out_note_7_connected) {
        if (curOutputs->cv_out_note_7 != prevOutputs->cv_out_note_7) {
            TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_note_7");
            JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_note_7);
            outDiff = true;
        }
    }
    if (curData->cv_out_note_8_connected) {
        if (curOutputs->cv_out_note_8 != prevOutputs->cv_out_note_8) {
            TJBox_ObjectRef objectRef = JBox_GetMotherboardObjectRef("/cv_outputs/cv_out_note_8");
            JBox_StoreMOMPropertyAsNumber(objectRef, kJBox_CVOutputValue, curOutputs->cv_out_note_8);
            outDiff = true;
        }
    }
    if (outDiff) {
        // Update previous outputs
        prevOutputs->copy(curOutputs);
    }
    // Store Data pointers
    myInstance->data_cur = curData;
    myInstance->data_prev = prevData;
    myInstance->outputs_cur = curOutputs;
    myInstance->outputs_prev = prevOutputs;
    // Store DSP pointers
    myInstance->dsp_cur = curDSP;
    myInstance->dsp_prev = prevDSP;
}


