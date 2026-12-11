// target_node : écoute les points cliqués dans RViz (outil "Publish Point")
// et les republie sur /target seulement s'ils tombent dans une case libre de la map.

#include <cmath>
#include <memory>

#include "rclcpp/rclcpp.hpp"
#include "geometry_msgs/msg/point_stamped.hpp"
#include "nav_msgs/msg/occupancy_grid.hpp"

class Target : public rclcpp::Node
{
public:
  Target()
  : Node("target")
  {
    // La map de Cartographer / slam_toolbox est publiée en "transient local" :
    // on prend la même QoS pour recevoir la dernière map dès le démarrage.

    map_sub_ = create_subscription<nav_msgs::msg::OccupancyGrid>(
      "/map", rclcpp::QoS(1).transient_local().reliable(),
      std::bind(&Target::map_callback, this, std::placeholders::_1));

    point_sub_ = create_subscription<geometry_msgs::msg::PointStamped>(
      "/clicked_point", 10,
      std::bind(&Target::point_callback, this, std::placeholders::_1));

    pub_ = create_publisher<geometry_msgs::msg::PointStamped>("/target", 10);

    RCLCPP_INFO(get_logger(), "target_node prêt : clique un point dans RViz");
  }

private:
  void map_callback(const nav_msgs::msg::OccupancyGrid::SharedPtr msg)
  {
    map_ = msg;  // on garde simplement la dernière map reçue
  }

  void point_callback(const geometry_msgs::msg::PointStamped::SharedPtr msg)
  {
    if (!map_) {
      RCLCPP_WARN(get_logger(), "Pas encore de map reçue, point ignoré");
      return;
    }

    if (msg->header.frame_id != map_->header.frame_id) {
      
      RCLCPP_WARN(get_logger(), "Point dans le repère '%s' au lieu de '%s' "
        "(mets Fixed Frame = map dans RViz), point ignoré",
        msg->header.frame_id.c_str(), map_->header.frame_id.c_str());

      return;
    }

    const auto & info = map_->info;

    // Conversion position (m) -> case de la grille (on suppose la map non tournée)

    const int i = static_cast<int>(std::floor((msg->point.x - info.origin.position.x) / info.resolution));
    const int j = static_cast<int>(std::floor((msg->point.y - info.origin.position.y) / info.resolution));

    if (i < 0 || j < 0 ||
      i >= static_cast<int>(info.width) || j >= static_cast<int>(info.height))
    {
      RCLCPP_WARN(get_logger(), "Point (%.2f, %.2f) hors de la map", msg->point.x, msg->point.y);
      return;
    }

    // 0 = libre, 100 = mur, -1 = inconnu. Cartographer donne des valeurs
    // intermédiaires : on accepte en dessous d'un seuil.
    const int8_t valeur = map_->data[j * info.width + i];
    if (valeur < 0 || valeur > free_threshold_) {
      RCLCPP_WARN(get_logger(), "Point (%.2f, %.2f) sur un obstacle ou une zone "
        "inconnue (valeur %d), ignoré", msg->point.x, msg->point.y, valeur);
      return;
    }

    pub_->publish(*msg);
    RCLCPP_INFO(get_logger(), "Nouvelle cible publiée sur /target : (%.2f, %.2f)",
      msg->point.x, msg->point.y);
  }

  const int free_threshold_ = 25;
  nav_msgs::msg::OccupancyGrid::SharedPtr map_;
  rclcpp::Subscription<nav_msgs::msg::OccupancyGrid>::SharedPtr map_sub_;
  rclcpp::Subscription<geometry_msgs::msg::PointStamped>::SharedPtr point_sub_;
  rclcpp::Publisher<geometry_msgs::msg::PointStamped>::SharedPtr pub_;
};

int main(int argc, char * argv[])
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<Target>());
  rclcpp::shutdown();
  return 0;
}
