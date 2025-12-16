# Import necessary modules
import paho.mqtt.client as mqtt  # Library for MQTT client functionality
from datetime import datetime  # Module for handling date and time

# ================= CONFIGURATION =================
# Define constants for MQTT broker connection and logging
BROKER_ADDRESS = "192.168.0.27"   # IP address of the Mosquitto MQTT broker
PORT = 1883  # Standard MQTT port
TOPIC = "blink/test"  # MQTT topic to subscribe to
LOG_FILE = "data_log.txt"  # File to log received messages
# ================================================

# Callback function called when the client connects to the broker
def on_connect(client, userdata, flags, rc):
    if rc == 0:
        # Connection successful
        print("Connected to MQTT Broker!")
        client.subscribe(TOPIC)  # Subscribe to the specified topic
        print(f"Subscribed to topic: {TOPIC}")
    else:
        # Connection failed
        print(f"Failed to connect, return code {rc}")

# Callback function called when a message is received on the subscribed topic
def on_message(client, userdata, message):
    payload = message.payload.decode()  # Decode the message payload from bytes to string
    timestamp = datetime.now().strftime("%Y-%m-%d %H:%M:%S")  # Get current timestamp in string format

    # Format the log line with timestamp, topic, and payload
    line = f"{timestamp},{message.topic},{payload}\n"

    # Append the log line to the log file
    with open(LOG_FILE, "a") as file:
        file.write(line)

    # Print the saved message to the console
    print("Saved:", line.strip())

# Main execution block
if __name__ == "__main__":
    client = mqtt.Client()  # Create an MQTT client instance

    # Assign callback functions
    client.on_connect = on_connect
    client.on_message = on_message

    # Connect to the MQTT broker
    client.connect(BROKER_ADDRESS, PORT, 60)
    # Start the network loop to handle MQTT messages
    client.loop_forever()
