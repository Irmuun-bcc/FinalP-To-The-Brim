#include "HingeAngle.h"
#include <IOKit/hid/IOHIDManager.h>
#include <IOKit/hid/IOHIDDevice.h>
#include <CoreFoundation/CoreFoundation.h>
#include <cstring>

using namespace std;

// macOS sensor HID: UsagePage 0x0020, Report ID 7 holds the lid tilt angle
// stored as a signed 32-bit integer in hundredths of a degree (unit exponent -2).
static constexpr int kSensorUsagePage = 0x0020;
static constexpr uint8_t kAngleReportID = 7;
static constexpr double kUnitScale = 0.01; // centidegrees -> degrees

struct HingeAngleImpl {
    IOHIDManagerRef manager = nullptr;
    IOHIDDeviceRef  device  = nullptr;
};

HingeAngle::HingeAngle() : impl(new HingeAngleImpl()) {
    HingeAngleImpl* p = static_cast<HingeAngleImpl*>(impl);

    p->manager = IOHIDManagerCreate(kCFAllocatorDefault, kIOHIDOptionsTypeNone);

    CFMutableDictionaryRef match = CFDictionaryCreateMutable(
        kCFAllocatorDefault, 0,
        &kCFTypeDictionaryKeyCallBacks,
        &kCFTypeDictionaryValueCallBacks);

    int usagePage = kSensorUsagePage;
    CFNumberRef upNum = CFNumberCreate(kCFAllocatorDefault, kCFNumberIntType, &usagePage);
    CFDictionarySetValue(match, CFSTR(kIOHIDPrimaryUsagePageKey), upNum);
    CFRelease(upNum);

    IOHIDManagerSetDeviceMatching(p->manager, match);
    CFRelease(match);

    IOHIDManagerScheduleWithRunLoop(p->manager, CFRunLoopGetMain(), kCFRunLoopDefaultMode);
    IOHIDManagerOpen(p->manager, kIOHIDOptionsTypeNone);

    // Grab the first (and only) matching device
    CFSetRef devices = IOHIDManagerCopyDevices(p->manager);
    if (devices) {
        CFIndex count = CFSetGetCount(devices);
        if (count > 0) {
            auto** arr = new CFTypeRef[count];
            CFSetGetValues(devices, arr);
            p->device = (IOHIDDeviceRef)arr[0];
            delete[] arr;
        }
        CFRelease(devices);
    }
}

HingeAngle::~HingeAngle() {
    HingeAngleImpl* p = static_cast<HingeAngleImpl*>(impl);
    if (p->manager) {
        IOHIDManagerClose(p->manager, kIOHIDOptionsTypeNone);
        CFRelease(p->manager);
    }
    delete p;
}

bool HingeAngle::isAvailable() {
    HingeAngleImpl* p = static_cast<HingeAngleImpl*>(impl);
    return p->device != nullptr;
}

double HingeAngle::readAngle() {
    HingeAngleImpl* p = static_cast<HingeAngleImpl*>(impl);
    if (!p->device) return -999.0;

    uint8_t buf[8] = {};
    CFIndex len = sizeof(buf);
    IOReturn ret = IOHIDDeviceGetReport(p->device, kIOHIDReportTypeInput, kAngleReportID, buf, &len);
    if (ret != kIOReturnSuccess || len < 5) return -999.0;

    // buf[0] = report ID, buf[1..4] = signed 32-bit angle in centidegrees
    int32_t raw = 0;
    memcpy(&raw, buf + 1, 4);
    return static_cast<double>(raw) * kUnitScale;
}
