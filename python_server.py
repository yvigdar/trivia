import socket

HOST = "127.0.0.1"
PORT = 40000

# Create a socket for the client
s = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
if s == -1:
    print("Failed to create a socket")
    exit(1)

# Connect to the server
conn_status = s.connect_ex((HOST, PORT))
if conn_status != 0:
    print(f"Failed to connect to the server. Error code: {conn_status}")
    s.close()
    exit(1)

# Get input from user
i = input("Send to server: ")
while i is not "Hello": 
    print(i)
    i = input("Send to server: ")

# Send and receive data
sent_bytes = s.sendall("Hello".encode())
if sent_bytes is None:
    print("Failed to send data to the server")
    s.close()
    exit(1)
    
received_data = s.recv(5)
if not received_data:
    print("No data received from the server")
    s.close()
    exit(1)

print(received_data.decode())

# Close the socket
try:
    s.close()
except OSError as e:
    print(f"Failed to close the socket. Error: {e}")
    exit(1)