library(ggplot2)

df <- read.csv("gyrodrift.csv")

ggplot(df, aes(x = time, y = x_angle,
               color = factor(trial))) +
  geom_line() +
  labs(
    title = "Gyroscope X-Axis Drift",
    x = "Time (s)",
    y = "Angle (degrees)",
    color = "Trial"
  ) +
  scale_y_continuous(
    breaks = scales::breaks_width(0.3)
  ) +
  theme_minimal()


ggplot(df, aes(x = time, y = y_angle,
               color = factor(trial))) +
  geom_line() +
  labs(
    title = "Gyroscope Y-Axis Drift",
    x = "Time (s)",
    y = "Angle (degrees)",
    color = "Trial"
  ) +
  scale_y_continuous(
    breaks = scales::breaks_width(0.3)
  ) +
  theme_minimal()

ggplot(df, aes(x = time, y = z_angle,
               color = factor(trial))) +
  geom_line() +
  labs(
    title = "Gyroscope Z-Axis Drift",
    x = "Time (s)",
    y = "Angle (degrees)",
    color = "Trial"
  ) +
  scale_y_continuous(
    breaks = scales::breaks_width(0.3)
  ) +
  theme_minimal()




df <- read.csv("fusionlog.csv")

ggplot(df, aes(x = time, y = roll,
               color = factor(trial))) +
  geom_line() +
  labs(
    title = "Fusion Roll Drift",
    x = "Time (s)",
    y = "Angle (degrees)",
    color = "Trial"
  ) +
  scale_y_continuous(
    breaks = scales::breaks_width(0.1)
  ) +
  theme_minimal()


ggplot(df, aes(x = time, y = pitch,
               color = factor(trial))) +
  geom_line() +
  labs(
    title = "Fusion Pitch Drift",
    x = "Time (s)",
    y = "Angle (degrees)",
    color = "Trial"
  ) +
  scale_y_continuous(
    breaks = scales::breaks_width(0.1)
  ) +
  theme_minimal()

ggplot(df, aes(x = time, y = yaw,
               color = factor(trial))) +
  geom_line() +
  labs(
    title = "Fusion Yaw Drift",
    x = "Time (s)",
    y = "Angle (degrees)",
    color = "Trial"
  ) +
  scale_y_continuous(
    breaks = scales::breaks_width(1)
  ) +
  theme_minimal()




df <- read.csv("tilttest.csv")

# which direction each trial tilted: x, y or z
df$direction <- sub("90_in_([xyz]).*", "\\1", df$axis)

# keep the matching angle for each row
df$angle <- ifelse(df$direction == "x", df$x_angle,
                   ifelse(df$direction == "y", df$y_angle, df$z_angle))

ggplot(df, aes(time, angle, colour = axis)) +
  geom_line() +
  facet_wrap(~ direction, ncol = 1) +
  labs(x = "Time (s)", y = "Tilt angle (deg)", colour = "Trial")





ggplot(subset(df, !grepl("RETEST", axis)), aes(time, angle, colour = axis)) +
  geom_line() +
  facet_wrap(~ direction, ncol = 1) +
  labs(x = "Time (s)", y = "Tilt angle (deg)", colour = "Trial")





plot_y <- function(trials, title, scales = "free_y") {
  s <- subset(df, axis %in% trials)
  
  long <- rbind(
    data.frame(time = s$time, trial = s$axis, measure = "y_angle", angle = s$y_angle),
    data.frame(time = s$time, trial = s$axis, measure = "x_angle", angle = s$x_angle)
  )
  
  ggplot(long, aes(time, angle, colour = trial)) +
    geom_line() +
    facet_wrap(~ measure, ncol = 1, scales = scales) +
    labs(title = title, x = "Time (s)", y = "Angle (deg)", colour = "Trial")
}

print(plot_y(c("90_in_y", "90_in_y2", "90_in_y3"), "Y tests"))
print(plot_y(c("90_in_yRETEST", "90_in_yRETEST2"), "Y retests", scales = "fixed"))


