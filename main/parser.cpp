
#include <set>
#include <cstring>
#include <esp_log.h>
#include "bt_hci_common.h"

static const char* TAG = "Device";

// Stats on what we've seen

class DeviceStats
{
public:
    DeviceStats(const uint8_t* aDeviceAddress);
    void ParseAdvert(uint8_t* anAdvert);
    // FIXME temp public so comparison overload can access it.  We should friend that really
    uint8_t iAddress[BD_ADDR_LEN];
private:
    uint16_t iAdvCount;
};
DeviceStats::DeviceStats(const uint8_t* aDeviceAddress)
    : iAdvCount(0)
{
    memcpy(iAddress, aDeviceAddress, BD_ADDR_LEN);
}
void DeviceStats::ParseAdvert(uint8_t* anAdvert)
{
    // Initially just inc the number of adverts seen
    iAdvCount++;
}
bool operator<(const DeviceStats& L, const DeviceStats& R)
{
    return (memcmp(L.iAddress, R.iAddress, BD_ADDR_LEN) < 0);
}

std::set<DeviceStats> gDevicesSeen;



extern "C" void ParseAdvert(const uint8_t* aData, size_t aDataLen)
{
    // Extract the device address
    ESP_LOG_BUFFER_HEXDUMP(TAG, aData, aDataLen, ESP_LOG_WARN);
    //DeviceStats d(NULL);
    //if (gDevicesSeen.find(d) == gDevicesSeen.end())
    //{
    //    gDevicesSeen.insert(d);
    //}
}

extern "C" void ReportStats()
{
    ESP_LOGI(TAG, "%d devices seen", gDevicesSeen.size());
}

