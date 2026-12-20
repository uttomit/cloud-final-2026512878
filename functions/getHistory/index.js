module.exports = async function (context, req) {
    // from/to অথবা start/end, যেটা dashboard পাঠায় সেটাই চলবে
    const from = Number(req.query.from || req.query.start);
    const to = Number(req.query.to || req.query.end);

    if (!from || !to) {
        context.res = { status: 400, body: "Use ?from=EPOCH_SECONDS&to=EPOCH_SECONDS" };
        return;
    }

    const all = context.bindings.readings || [];
    const readings = all
        .filter(r => r._ts >= from && r._ts <= to)
        .sort((a, b) => a._ts - b._ts);

    context.res = {
        status: 200,
        headers: { "Content-Type": "application/json" },
        body: { count: readings.length, readings: readings }
    };
};