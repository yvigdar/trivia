import socket

HOST = "127.0.0.1"
PORT = 40000

# Create a socket for the client
try:
    s = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
except:
    print("Failed to create a socket")
    exit(1)

# Connect to the server
try:
    conn_status = s.connect((HOST, PORT))
except:
    print(f"Failed to connect to the server.")
    s.close()
    exit(1)


# Recieve data from the server
received_data = s.recv(5)
if not received_data:
    print("No data received from the server")
    s.close()
    exit(1)

print(received_data.decode())

# Send data to the server
sent_bytes = s.sendall("Hello".encode())
if sent_bytes == 0:
    print("Failed to send data to the server")
    s.close()
    exit(1)

# Close the socket
try:
    s.close()
except OSError as e:
    print(f"Failed to close the socket. Error: {e}")
    exit(1)