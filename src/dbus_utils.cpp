#include "dbus_utils.hpp"

#include <chrono>

bool isFRUAccessible()
{
    std::shared_ptr<sdbusplus::asio::connection> dbus = getSdBus();
    auto fruAvailableCall =
        dbus->new_method_call(fruService, fruObjectPath, PROP_INTF, "GetAll");
    fruAvailableCall.append(fruIntf);

    try
    {
        auto fruAvailableReply = dbus->call(fruAvailableCall);
        return true;
    }
    catch (const std::exception& e)
    {
        return false;
    }
}

double getSensorvalueImpl(std::string sensorName)
{
    std::shared_ptr<sdbusplus::asio::connection> dbus = getSdBus();

    // Step 1: Get all paths implementing Sensor.Value under /sensors
    std::vector<std::string> sensorPaths;
    try
    {
        auto getSubTree = dbus->new_method_call(mapperService, mapperPath,
                                                mapperIntf, "GetSubTreePaths");
        getSubTree.append(sensorBasePath, 0,
                          std::vector<std::string>{sensorValueIntf});
        auto reply = dbus->call(getSubTree);
        reply.read(sensorPaths);
    }
    catch (const std::exception& e)
    {
        return std::numeric_limits<double>::quiet_NaN();
    }

    // Step 2: Find path whose last component starts with sensorName
    std::string matchedPath;
    for (const auto& path : sensorPaths)
    {
        auto lastSlash = path.rfind('/');
        if (lastSlash == std::string::npos)
        {
            continue;
        }
        std::string objName = path.substr(lastSlash + 1);
        if (objName.rfind(sensorName, 0) == 0)
        {
            matchedPath = path;
            break;
        }
    }

    if (matchedPath.empty())
    {
        return std::numeric_limits<double>::quiet_NaN();
    }

    // Step 3: Resolve service name for the matched path
    std::map<std::string, std::vector<std::string>> serviceMap;
    try
    {
        auto getObject = dbus->new_method_call(mapperService, mapperPath,
                                               mapperIntf, "GetObject");
        getObject.append(matchedPath,
                         std::vector<std::string>{sensorValueIntf});
        auto reply = dbus->call(getObject);
        reply.read(serviceMap);
    }
    catch (const std::exception& e)
    {
        return std::numeric_limits<double>::quiet_NaN();
    }

    if (serviceMap.empty())
    {
        return std::numeric_limits<double>::quiet_NaN();
    }

    const std::string& service = serviceMap.begin()->first;

    // Step 4: Read the Value property from Sensor.Value interface
    std::variant<double> valueVariant;
    try
    {
        auto getVal = dbus->new_method_call(
            service.c_str(), matchedPath.c_str(), PROP_INTF, "Get");
        getVal.append(sensorValueIntf, "Value");
        auto reply = dbus->call(getVal);
        reply.read(valueVariant);
        return std::get<double>(valueVariant);
    }
    catch (const std::exception& e)
    {
        return std::numeric_limits<double>::quiet_NaN();
    }
}
