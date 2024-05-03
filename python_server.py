import socket
import json
import struct

IP = '127.0.0.1'
PORT = 40000

def send_message(sock, message_type, message_content):
    json_data = json.dumps(message_content).encode('utf-8')
    
    code = struct.pack('B', message_type)
    size = struct.pack('I', len(json_data))
    message = code + size + json_data
    
    try:
        sock.sendall(message)
    except socket.error as e:
        print(f"Error sending message: {e}")
        raise

def receive_response(sock):
    try:
        # Receive the response code (1 byte)
        response_code = struct.unpack('B', sock.recv(1))[0]
        
        # Receive the response size (4 bytes)
        response_size = struct.unpack('I', sock.recv(4))[0]
        
        # Receive the response JSON
        response_json = sock.recv(response_size).decode('utf-8')
        
        # Print the response code and JSON
        print(f"Response Code: {response_code}")
        print(f"Response JSON: {response_json}")
        
    except socket.error as e:
        print(f"Error receiving response: {e}")
        raise
    
def main():
    try:
        sock = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
    except socket.error as e:
        print(f"Error creating socket: {e}")
        return

    try:
        sock.connect((IP, PORT))
        print(f"Connected to server at {IP}:{PORT}")
        
        login_message = {
            'username': 'user2',
            'password': '1234'
        }
        send_message(sock, 2, login_message)
        receive_response(sock)
        
        # signup_message = {
        #     'username': 'user1',
        #     'password': '1234',
        #     'email': 'user1@gmail.com'
        # }
        # send_message(sock, 1, signup_message)
        # receive_response(sock)
        
    except socket.error as e:
        print(f"Socket error: {e}")
    except Exception as e:
        print(f"Exception: {e}")
    finally:
        # Close the socket
        try:
            sock.close()
            print("Disconnected from the server")
        except socket.error as e:
            print(f"Error closing socket: {e}")

if __name__ == '__main__':
    main()