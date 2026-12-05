// Topic: Java Socket - Date Server
// Compile: javac DateServer.java
// Run first: java DateServer
import java.net.*;
import java.io.*;
import java.util.Date;

public class DateServer {
    public static void main(String[] args) {
        try {
            ServerSocket server = new ServerSocket(6013);
            System.out.println("Server is waiting...");

            while (true) {
                Socket client = server.accept();

                PrintWriter output =
                    new PrintWriter(client.getOutputStream(), true);

                output.println(new Date());
                client.close();
            }
        } catch (IOException e) {
            System.out.println("Server error: " + e.getMessage());
        }
    }
}