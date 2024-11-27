#include "email_client.h"
#include "wifi_manager.h"

using namespace mail;

static SMTPSession g_smtpSession;

SMTPSession& EmailClient::session() { return g_smtpSession; }

void EmailClient::begin() {
	// Nothing heavy here; session configured per send
}

bool EmailClient::sendAlert(const String &subject, const String &body) {
	if (!net::WiFiManager::ensureConnected(10000)) {
		return false;
	}

	ESP_Mail_Session mailSession;
	mailSession.server.host_name = SMTP_HOST;
	mailSession.server.port = SMTP_PORT;
	mailSession.login.email = AUTHOR_EMAIL;
	mailSession.login.password = AUTHOR_PASSWORD;
	mailSession.login.user_domain = F("");

	SMTP_Message message;
	message.sender.name = AUTHOR_NAME;
	message.sender.email = AUTHOR_EMAIL;
	message.subject = subject;
	message.addRecipient(RECIPIENT_NAME, RECIPIENT_EMAIL);
	message.text.content = body;
	message.text.charSet = F("us-ascii");
	message.text.transfer_encoding = Content_Transfer_Encoding::enc_7bit;

	if (!g_smtpSession.connect(&mailSession)) {
		return false;
	}
	bool result = MailClient.sendMail(&g_smtpSession, &message);
	g_smtpSession.closeSession();
	return result;
}




