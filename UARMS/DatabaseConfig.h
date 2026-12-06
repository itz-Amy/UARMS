#pragma once

using namespace System;

public ref class DatabaseConfig abstract sealed
{
public:
    static String^ GetConnectionString()
    {
        // Optional override: set UARMS_CONNECTION_STRING to point at a different server
        String^ connectionString =
            Environment::GetEnvironmentVariable("UARMS_CONNECTION_STRING");

        if (String::IsNullOrWhiteSpace(connectionString))
        {
            // Default: local MySQL (AMPPS/XAMPP) with the uarms database
            connectionString =
                "datasource = localhost;port=3306;"
                "username = root; password = mysql; database = uarms;"
                "SslMode = none;";
        }

        return connectionString;
    }
};