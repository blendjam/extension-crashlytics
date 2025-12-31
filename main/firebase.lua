local M = {}
local function analytics_callback(self, message_id, message)
    if message_id == firebase.analytics.MSG_ERROR then
        print("Firebase Analytics ERROR: " .. message.error)
    elseif message_id == firebase.analytics.MSG_INSTANCE_ID then
        print("Firebase Analytics Instance ID: " .. message.instance_id)
    end
end

function M:init()
    if firebase then
        firebase.set_callback(function(self, message_id, message)
            if message_id == firebase.MSG_INITIALIZED then
                print("Firebase Initalized")
                firebase.get_installation_auth_token()
                firebase.get_installation_id()
                if firebase.analytics then
                    print("Analytics Exists")
                    firebase.analytics.set_callback(analytics_callback)
                    firebase.analytics.initialize()
                    firebase.analytics.set_enabled(true)
                    firebase.analytics.set_user_id("USER007")
                    firebase.analytics.log_table("app_open", {user = "USER007"})
                end
            end
        end)
        firebase.initialize()
    end
end

return M;