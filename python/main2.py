# pip install pyserial
import serial.tools.list_ports

# Lister les ports disponibles
ports = serial.tools.list_ports.comports()
serialInst = serial.Serial()
portsList = []

for one in ports:
    portsList.append(str(one))
    print(str(one))

# Sélection du port COM
com = input("Select COM Port (just the number, e.g., 3 for COM3): ")

for i in range(len(portsList)):
    if portsList[i].startswith("COM" + str(com)):
        use = "COM" + str(com)
        print(f"Using port: {use}")

# Configuration du port série
serialInst.baudrate = 115200  # IMPORTANT : doit correspondre au Serial.begin côté Arduino
serialInst.port = use
serialInst.open()

# Envoi en boucle des 4 angles
while True:
    try:
        print("\nEntrez les 4 angles des servos (entre 0 et 180) :")
        angles = []
        for i in range(4):
            angle = int(input(f"Servo {i+1} : "))
            if angle < 0 or angle > 180:
                raise ValueError("Angle must be between 0 and 180.")
            angles.append(angle)
        
        # Convertir en bytes et envoyer
        angle_bytes = bytearray(angles)
        serialInst.write(angle_bytes)

    except ValueError as e:
        print(f"Erreur : {e}")
    except KeyboardInterrupt:
        print("Fermeture de la connexion.")
        serialInst.close()
        break
