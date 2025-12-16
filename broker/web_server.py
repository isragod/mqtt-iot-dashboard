# Import necessary modules
from flask import Flask, render_template, jsonify  # Flask for web server, render_template for HTML, jsonify for JSON responses
import time  # Though not used in this code, imported (possibly for future use)

# Create a Flask application instance
app = Flask(__name__)

# Define the log file path
LOG_FILE = "data_log.txt"

# Route for the home page
@app.route("/")
def index():
    # Render the index.html template
    return render_template("index.html")

# Route for fetching data as JSON
@app.route("/data")
def data():
    # Initialize lists for timestamps and values
    timestamps = []
    values = []

    # Open the log file and read the last 50 lines
    with open(LOG_FILE, "r") as f:
        for line in f.readlines()[-50:]:  # Get the last 50 samples
            try:
                # Split the line into timestamp, topic, and value
                ts, topic, value = line.strip().split(",")
                # Append timestamp and convert value to float
                timestamps.append(ts)
                values.append(float(value))
            except:
                # Skip lines that don't match the expected format
                pass

    # Return the data as a JSON response
    return jsonify({
        "timestamps": timestamps,
        "values": values
    })

# Main execution block
if __name__ == "__main__":
    # Run the Flask app on all interfaces, port 5000, with debug mode enabled
    app.run(host="0.0.0.0", port=5000, debug=True)
