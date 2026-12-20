% ThingSpeak > Apps > MATLAB Analysis > New > "Custom (no starter code)"
% Sends an SMS through Twilio. A React (field2 = 1) runs this analysis.
% Put your real values in ThingSpeak ONLY. Never upload real keys to GitHub.

accountSid = 'YOUR_TWILIO_ACCOUNT_SID';
authToken  = 'YOUR_TWILIO_AUTH_TOKEN';
toNumber   = '+91XXXXXXXXXX';     % your phone (a Twilio trial account must verify this number)
fromNumber = '+1XXXXXXXXXX';      % your Twilio phone number

url = ['https://api.twilio.com/2010-04-01/Accounts/' accountSid '/Messages.json'];
opt = weboptions();
opt.Username = accountSid;
opt.Password = authToken;

body = 'ALERT: Gas leakage detected! Ventilate the area and move away from the source.';
webwrite(url, 'To', toNumber, 'From', fromNumber, 'Body', body, opt);
disp('SMS request sent');
