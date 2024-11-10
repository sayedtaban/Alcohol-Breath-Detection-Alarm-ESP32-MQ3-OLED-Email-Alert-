#pragma once

#include <ESP_Mail_Client.h>
#include "config.h"

namespace mail {
class EmailClient {
public:
    static void begin();
    static bool sendAlert(const String &subject, const String &body);
private:
    static SMTPSession& session();
};
}



