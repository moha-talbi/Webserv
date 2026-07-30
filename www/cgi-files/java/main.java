import java.io.*;

class PrintLN {
    public static void main(String[] args)
    {
        System.out.println( "<html>");
        System.out.println( "<head><title>CGI Java example</title></head>");
        System.out.println( "<body>");
        System.out.println( "<h1>Hello, World!</h1>");
        System.out.println( "<p>Hello from Java, this message is sponsered by jvm</p>");
        String query_string =  System.getenv("QUERY_STRING");
        if (query_string != null)
            System.out.println( "<p>You entered this as query string:"+ query_string+"</p>");
        System.out.println( "</body>");
        System.out.println( "</html>");
    }
}
