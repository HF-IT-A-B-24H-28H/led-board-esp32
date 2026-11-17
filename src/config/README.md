# Application specific configuration

- [Application specific configuration](#application-specific-configuration)
  - [Overview](#overview)
  - [Creating Application-Specific Configurations](#creating-application-specific-configurations)

## Brief overview

This directory contains application- and location-specific configuration files.  

A template configuration is provided in the `./default` folder. It defines *weak* default values for configuration parameters, which can be overridden as needed.

Your local configuration files should be placed in the `./local` folder.

Since local configuration files may contain sensitive information (for example, WiFi passwords or credentials), the `./local` folder is excluded from version control via a corresponding `.gitignore` entry.

## Creating Application-Specific Configurations

To adapt the application to your specific environment (for example, to connect to a local WiFi network), follow these steps:

1. Copy the required configuration file from the `./default` folder to the `./local` folder
2. Remove the **“do not edit”** warning from the copied file
3. Delete any configuration entries you do **not** want to override
4. Remove the `__attribute__((weak))` declaration so that your local configuration takes effect
