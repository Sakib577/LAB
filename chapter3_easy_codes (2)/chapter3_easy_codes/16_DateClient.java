// Topic: Java Socket - Date Client
// Compile: javac DateClient.java
// Run after starting DateServer: java DateClient
import java.net.*;
import java.io.*;

public class DateClient {
    public static void main(String[] args) {
        try {
            // Connect to server on the same computer
            Socket client = new Socket("127.0.0.1", 6013);

            BufferedReader input = new BufferedReader(
                new InputStreamReader(client.getInputStream())
            );

            // Receive and print server's message
            String date = input.readLine();
            System.out.println("Server date: " + date);

            client.close();
        } catch (IOException e) {
            System.out.println("Client error: " + e.getMessage());
        }
    }
}