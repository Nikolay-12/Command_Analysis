#include "command_analysis.h"


namespace commandAnalyzer
{
    struct instance_t
    {
        //const descriptor_t* d; 
        bool isCorrect;
        String device_name;
        String main_key;
        String left_data;
        float float_data[5];
        int int_data[5];
    };
    instance_t instance;

    void extractFloatData(String data, int amount){ // 2_5_0.1_67 -> {2.0, 5.0, 0.1, 67.0}
        for (size_t i = 0; i < amount-1; i++){
            int separator_index = data.indexOf("_");
            String str_num = data;
            str_num.remove(separator_index);
            float num = str_num.toFloat();
            instance.float_data[i] = num;
            data = data.substring(separator_index + 1);
        }
        float num = data.toFloat();
        instance.float_data[amount-1] = num;
    }
    void extractIntData(String data, int amount){ // 2_5_6_8 -> {2, 5, 6, 8}
        for (size_t i = 0; i < amount-1; i++){
            int separator_index = data.indexOf("_");
            String str_num = data;
            str_num.remove(separator_index);
            int num = str_num.toInt();
            instance.int_data[i] = num;
            data = data.substring(separator_index + 1);
        }
        int num = data.toInt();
        instance.int_data[amount-1] = num;
    }
    

    void analyser(String command){
        int index_for_device_name = command.indexOf(":"); //Определение устройства
        instance.device_name = command;
        instance.device_name.remove(index_for_device_name);
        command = command.substring(index_for_device_name + 1);
        int index_for_main_key = command.indexOf(":"); //Определение типа команды
        instance.main_key = command;
        instance.main_key.remove(index_for_main_key);
        command = command.substring(index_for_main_key + 1);
        int index_for_end = command.indexOf(";");
        command.remove(index_for_end);
        instance.isCorrect = true;
        
        if ((instance.device_name == "DAC")&&(instance.main_key == "settings")) {
            instance.left_data = command;
            extractFloatData(instance.left_data, 4);
        }
        if ((instance.device_name == "DAC")&&(instance.main_key == "V")) {
            instance.left_data = command;
            extractFloatData(instance.left_data, 1);
        }
        if ((instance.device_name == "MUX16")&&(instance.main_key == "open")) {
            instance.left_data = command;
            extractIntData(instance.left_data, 1);
        }
        if ((instance.device_name == "MUX16")&&(instance.main_key == "switch")) {
            instance.left_data = command;
            extractFloatData(instance.left_data, 1);
        }
        command = "";
    }

    String getDevice(){
        return instance.device_name;
    }
    String getKey(){
        return instance.main_key;
    }
    float getFloatData(int i){
        return instance.float_data[i];
    }
    int getIntData(int i){
        return instance.int_data[i];
    }
    void deleteDeviceNameAndKey(){
        instance.device_name = "";
        instance.main_key = "";
    }
    void checkData(){
        if (instance.isCorrect){
            Serial.print("device_name="); Serial.print(instance.device_name); 
            Serial.print("main_key="); Serial.println(instance.main_key);
            for (int i = 0; i < 5; i++) {
                Serial.println(instance.float_data[i]);
            }
        }
    }
}
