import sqlite3

conn = sqlite3.connect('meteo.db')
cursor = conn.cursor()

cursor.execute("SELECT * FROM sensor_data ORDER BY id DESC LIMIT 10")
rows = cursor.fetchall()

print(f"{'ID':<5} | {'Температура (°C)':<18} | {'Тиск (mmHg)':<15} | {'Час'}")
print("-" * 65)

for row in rows:
    print(f"{row[0]:<5} | {row[1]:<18} | {row[2]:<15} | {row[3]}")

conn.close()