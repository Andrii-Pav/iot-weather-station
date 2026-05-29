from flask import Flask, request, jsonify, render_template
import sqlite3

app = Flask(__name__)

@app.route('/')
def index():
    conn = sqlite3.connect('meteo.db')
    cursor = conn.cursor()
    cursor.execute("SELECT * FROM sensor_data ORDER BY id DESC LIMIT 15")
    rows = cursor.fetchall()
    conn.close()
    return render_template('index.html', rows=rows)

@app.route('/data', methods=['POST'])
def receive_data():
    data = request.get_json()
    
    if not data:
        return jsonify({"error": "No JSON"}), 400

    temp = data.get('temperature')
    press = data.get('pressure')

    if temp is None or press is None:
        return jsonify({"error": "Missing data"}), 400

    conn = sqlite3.connect('meteo.db')
    cursor = conn.cursor()
    cursor.execute("INSERT INTO sensor_data (temperature, pressure) VALUES (?, ?)", (temp, press))
    conn.commit()
    conn.close()

    return jsonify({"status": "success"}), 200

if __name__ == '__main__':
    app.run(host='0.0.0.0', port=5000)