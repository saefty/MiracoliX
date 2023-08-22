#include "MeshService.h"
#include "config.h"

#define MESH_SSID "MiracoliX"
#define MESH_PASSWORD "12345678"
#define MESH_PORT 5555

// contstructor
MeshService::MeshService(Scheduler *taskScheduler)
{
    this->_taskScheduler = taskScheduler;
}

void MeshService::init()
{
    WiFi.setTxPower(WIFI_POWER_MINUS_1dBm);
    _mesh.setDebugMsgTypes(ERROR | STARTUP); // set before init() so that you can see startup messages
    _mesh.init(MESH_SSID, MESH_PASSWORD, _taskScheduler, MESH_PORT);
    _mesh.onReceive([this](uint32_t from, String &msg)
                    { this->onReceive(from, msg); });
    _mesh.onNewConnection([this](uint32_t nodeId)
                          { this->onNewConnection(nodeId); });
    _mesh.onChangedConnections([this]()
                               { this->onChangedConnections(); });
    _mesh.onNodeTimeAdjusted([this](int32_t offset)
                             { this->onNodeTimeAdjusted(offset); });
}

void MeshService::sendMessage()
{
    Serial.printf("startHere: Send rssi=%d dBm\n", WiFi.RSSI());
    String msg = "Hello from node ";
    msg += _mesh.getNodeId();
    _mesh.sendBroadcast(msg);
}

void MeshService::onReceive(uint32_t from, String &msg)
{
    Serial.printf("startHere: Received from %u msg=%s, rssi=%s dBm\n", from, msg.c_str(), String(WiFi.RSSI()));
}

void MeshService::onNewConnection(uint32_t nodeId)
{
    Serial.printf("startHere: New Connection, nodeId = %u\n", nodeId);
}

void MeshService::onChangedConnections()
{
    Serial.printf("startHere: Changed connections\n");
}

void MeshService::onNodeTimeAdjusted(int32_t offset)
{
    Serial.printf("startHere: Time adjusted %u. Offset = %d\n", _mesh.getNodeTime(), offset);
}

void MeshService::update()
{
    this->_mesh.update();
}