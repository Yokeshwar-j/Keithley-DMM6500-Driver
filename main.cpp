    #include <iostream>
    #include <string>
    #include <visa.h>
    using namespace std;
    int main(){
        ViSession rm = VI_NULL;
        ViSession ins =VI_NULL;
        ViStatus sta;
        sta = viOpenDefaultRM(&rm);
        if (sta < VI_SUCCESS){
            cout << "cant open VISA resource Manager\n";
            return 1;}
        const char* rs = "TCPIP0::192.168.1.69::5025::SOCKET";
        sta = viOpen(rm, rs,VI_NO_LOCK,10000, &ins); //exclusive
        if (sta< VI_SUCCESS){
            cout << "cant connect to DMM\n";
            viClose(rm);
            return 1;
        }
        viSetAttribute(ins,VI_ATTR_TMO_VALUE,5000);
        viSetAttribute(ins, VI_ATTR_TERMCHAR_EN, VI_TRUE);
        viSetAttribute(ins,VI_ATTR_SEND_END_EN,VI_FALSE);
        string command = "*IDN?\n";
        ViUInt32 bytesWritten = 0;
        sta = viWrite(ins,reinterpret_cast <ViBuf> (command.data()),static_cast <ViUInt32>(command.size()),&bytesWritten);
        if (sta < VI_SUCCESS){
            cout << "Failed to send SCPI command\n";
            viClose(ins);
            viClose(rm);
            return 1;
        }
        char buffer[1024] = {};
        ViUInt32 bytesRead = 0;
        sta = viRead(ins,reinterpret_cast<ViBuf> (buffer),sizeof(buffer) - 1,&bytesRead);
        if (sta< VI_SUCCESS) {
            cout <<"Failed to read DMM response\n";
            viClose(ins);
            viClose(rm);
            return 1;
        }
        buffer[bytesRead] = '\0';
        cout << "\nDMM Identification: " << buffer << "\n";
        
        //read
        int ch;
        cout << "\n---DMM6500 DRIVER---\n";
        do{
        cout << "1. DC Voltage\n2. AC Voltage\n3. DC Current\n4. AC Current\n5. Resistance\n6. Frequency\n7. Time Period\n8. Eexit\nEnter choice:";
        cin >> ch;  
        switch(ch)
        {
        case 1:
            command = ":SENS:FUNC \"VOLT:DC\"\n";break;
        case 2:
            command = ":SENS:FUNC \"VOLT:AC\"\n";break;
        case 3:
            command = ":SENS:FUNC \"CURR:DC\"\n";break;
        case 4:
            command = ":SENS:FUNC \"CURR:AC\"\n";break;
        case 5:
            command = ":SENS:FUNC \"RES\"\n";break;
        case 6:
            command = ":SENS:FUNC \"FREQ\"\n";break;
        case 7:
            command = ":SENS:FUNC \"PER\"\n";break;
        case 8:
            cout<<"closing";viClose(ins);viClose(rm);return 1; break;
        default:
            cout << "Invalid choice!\n";break;
        }
        //command = ":SENS:FUNC \"VOLT:DC\"\n";
        sta = viWrite(ins,reinterpret_cast <ViBuf>(command.data()),static_cast <ViUInt32> (command.size()),&bytesWritten);
        if (sta < VI_SUCCESS){
            cout << "Failed to send SCPI command\n";
            viClose(ins);
            viClose(rm);
            return 1;
        }
        command = ":READ?\n";
        sta = viWrite(ins,reinterpret_cast <ViBuf>(command.data()),static_cast <ViUInt32>(command.size()),&bytesWritten);
        if (sta < VI_SUCCESS){
            cout << "Failed to send SCPI command\n";
            viClose(ins);
            viClose(rm);
            return 1;
        }
        buffer[0] = '\0';
        bytesRead = 0;
        sta = viRead(ins,reinterpret_cast <ViBuf>(buffer),sizeof(buffer) - 1,&bytesRead);
        if (sta < VI_SUCCESS) {
            cout << "Failed to read DMM response\n";
            viClose(ins);
            viClose(rm);
            return 1;
        }
        buffer[bytesRead] = '\0';
        cout << "Readings: " << buffer << "\n";
    }while(ch!=8);
        viClose(ins);
        viClose(rm);
        return 0;
    }
