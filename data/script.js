function extractNumber(data) {
    if (typeof data === "number") return data;
    if (typeof data === "string") return parseFloat(data);
    if (typeof data === "object" && data !== null) {
        const vals = Object.values(data);
        if (vals.length > 0 && typeof vals[0] === "number") return vals[0];
    }
    return NaN;
}

function extractArray(data) {
    if (Array.isArray(data)) return data.map(Number);
    if (typeof data === "object" && data !== null) {
        const vals = Object.values(data);
        for (let v of vals) {
            if (Array.isArray(v)) return v.map(Number);
        }
    }
    return [];
}

async function updateSensor(prefix, currUrl, meanUrl, historyUrl) {
    try {
        const [currRes, meanRes, histRes] = await Promise.all([
            fetch(currUrl), fetch(meanUrl), fetch(historyUrl)
        ]);
        if (currRes.ok) {
            const val = extractNumber(await currRes.json());
            if (!isNaN(val)) document.getElementById(`${prefix}-curr`).textContent = val.toFixed(1);
        }
        if (meanRes.ok) {
            const val = extractNumber(await meanRes.json());
            if (!isNaN(val)) document.getElementById(`${prefix}-mean`).textContent = val.toFixed(1);
        }
        if (histRes.ok) {
            const arr = extractArray(await histRes.json());
            if (arr.length > 0) {
                document.getElementById(`${prefix}-min`).textContent = Math.min(...arr).toFixed(1);
                document.getElementById(`${prefix}-max`).textContent = Math.max(...arr).toFixed(1);
            }
        }
    } catch (err) { }
}

async function updatePump() {
    try {
        const res = await fetch("api/pumpstatus");
        if (!res.ok) return;
        const data = await res.json();
        const badge = document.getElementById("pump-badge");
        const raw = typeof data === "object" && data !== null ? Object.values(data)[0] : data;
        const isOn = raw === true || raw === 1 || String(raw).toUpperCase() === "ON" || String(raw).toUpperCase() === "ACTIVE";

        if (isOn) {
            badge.textContent = "ON (PUMPING)";
            badge.className = "badge pump-on";
        } else {
            badge.textContent = "OFF (STANDBY)";
            badge.className = "badge pump-off";
        }
    } catch (err) { }
}

async function refreshDashboard() {
    await Promise.all([
        updateSensor("temp", "api/temp", "api/meantemp", "api/tempreadings"),
        updateSensor("hum", "api/humidity", "api/meanhumidity", "api/humidityreadings"),
        updateSensor("lux", "api/lux", "api/meanlux", "api/luxreadings"),
        updateSensor("cap", "api/capacitance", "api/meancapacitance", "api/capacitancereadings"),
        updatePump()
    ]);
}

refreshDashboard();
setInterval(refreshDashboard, 2000);