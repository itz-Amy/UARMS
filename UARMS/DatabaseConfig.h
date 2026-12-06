#pragma once

using namespace System;

public ref class DatabaseConfig abstract sealed
{
public:
    static String^ GetConnectionString()
    {
        String^ connectionString =
            Environment::GetEnvironmentVariable(
                "UARMS_CONNECTION_STRING");

        if (String::IsNullOrWhiteSpace(connectionString))
        {
            throw gcnew InvalidOperationException(
                "UARMS_CONNECTION_STRING is not configured.");
        }

        return connectionString;
    }
};
