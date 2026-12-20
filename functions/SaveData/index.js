// Dew point using the S11 formula, rounded to 2 decimals
function calcDewPoint(t, rh) {
    const g = Math.log(rh / 100) + (17.62 * t) / (243.12 + t);
    return Math.round(((243.12 * g) / (17.62 - g)) * 100) / 100;
}

// Status bands: below 2 DRY, 2 up to 10 SAFE, 10 or higher FOXING RISK
function dewStatus(dewPoint) {
    if (dewPoint < 2) return "DRY";
    if (dewPoint < 10) return "SAFE";
    return "FOXING RISK";
}

module.exports = async function (context, req) {
    const data = req.body;

    if (!data) {
        context.res = { status: 400, body: "No sensor data received" };
        return;
    }

    const temperature = Number(data.temperature);
    const humidity = Number(data.humidity);

    if (!Number.isFinite(temperature) || !Number.isFinite(humidity) || humidity <= 0) {
        context.res = { status: 400, body: "Invalid temperature or humidity" };
        return;
    }

    // Computed on the server so the stored value is always correct
    const dewPoint = calcDewPoint(temperature, humidity);
    const status = dewStatus(dewPoint);

    const sensorData = {
        id: Date.now().toString(),
        deviceId: data.deviceId || "ESP32-S3",
        scenario: data.scenario || "S11",
        temperature: temperature,
        humidity: humidity,
        dewPoint: dewPoint,
        status: status,
        msgCount: data.msgCount,
        humidityAlert: humidity > 55,
        highTemp: temperature > 30,
        timestamp: new Date().toISOString()
    };

    // Save to Cosmos DB
    context.bindings.outputDocument = sensorData;

    // Push the same reading to every dashboard connected to the "sensors" hub
    context.bindings.signalRMessages = [{
        target: "newReading",
        arguments: [{
            id: sensorData.id,
            deviceId: sensorData.deviceId,
            scenario: sensorData.scenario,
            temperature: sensorData.temperature,
            humidity: sensorData.humidity,
            dewPoint: sensorData.dewPoint,
            status: sensorData.status,
            msgCount: sensorData.msgCount,
            humidityAlert: sensorData.humidityAlert,
            highTemp: sensorData.highTemp,
            timestamp: sensorData.timestamp
        }]
    }];

    context.log("Saved and broadcast 1 reading, dewPoint=" + dewPoint + " status=" + status);

    context.res = {
        status: 200,
        body: "Sensor data saved to Cosmos DB and broadcast via SignalR"
    };
};