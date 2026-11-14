#pragma once
#include <boost/asio/io_context.hpp>
#include <sdbusplus/asio/connection.hpp>

#include <chrono>
#include <iostream>
#include <limits>
#include <map>
#include <set>
#include <string>
#include <variant>
#include <vector>

constexpr auto fruService = "xyz.openbmc_project.FruDevice";
constexpr auto fruObjectPath = "/xyz/openbmc_project/FruDevice";
constexpr auto fruIntf = "xyz.openbmc_project.FruDeviceManager";

constexpr auto mapperService = "xyz.openbmc_project.ObjectMapper";
constexpr auto mapperPath = "/xyz/openbmc_project/object_mapper";
constexpr auto mapperIntf = "xyz.openbmc_project.ObjectMapper";
constexpr auto sensorValueIntf = "xyz.openbmc_project.Sensor.Value";
constexpr auto sensorBasePath = "/xyz/openbmc_project/sensors";

constexpr auto PROP_INTF = "org.freedesktop.DBus.Properties";

// Helper: Get system DBus connection
inline std::shared_ptr<sdbusplus::asio::connection> getSdBus()
{
    static boost::asio::io_context io_context;
    static std::shared_ptr<sdbusplus::asio::connection> conn =
        std::make_shared<sdbusplus::asio::connection>(io_context);
    return conn;
}

// Check if FRU is accessible
bool isFRUAccessible();

// Read sensor value from D-Bus by matching sensor name prefix
double getSensorvalueImpl(std::string sensorName);
